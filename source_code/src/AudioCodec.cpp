// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "AudioCodec.h"

constexpr double TWO_POW_64 = 18446744073709551616.0;
constexpr double TWO_PI = 2.0 * std::numbers::pi;

AudioCodec::AudioCodec(std::vector<float>& audioStream, const int audioSampleRate, const int audioResolution) : audioStream(audioStream), audioSampleRate(audioSampleRate), audioResolution(audioResolution){

}

AudioCodec::~AudioCodec() {};

// Master Oscillator that serves as Local Oscillator
//
// The phase accumulator ist calculated in uint64_t to prevent phase
// drifts and makes it obsoltet do deal with over- and underflow
void AudioCodec::masterOscillator(const double cwFrequency){
    uint64_t phaseIncrement = std::llround(cwFrequency / audioSampleRate * TWO_POW_64);
    double circularVector = phaseAccu1 / TWO_POW_64 * TWO_PI;
    sinLo = std::sin(circularVector) * amplitude;
    cosLo = std::cos(circularVector) * amplitude;
    // Calculating phase steps from frequency and sample rate
    phaseAccu1 += phaseIncrement;
    return;
}

void AudioCodec::setMaximumAmplitude(const double maxAmplitude){
    amplitude = maxAmplitude;
}

double AudioCodec::IqModulator(double iPart, double qPart){
    return iPart * cosLo + qPart * sinLo;
}

double AudioCodec::aModulator(double amSignal){
    return AudioCodec::IqModulator(0, amSignal);
}

// Frequency modulator
double AudioCodec::fModulator(double fmSignal, double fmDeviation){
    int64_t phaseIncrement = std::llround(fmDeviation / audioSampleRate * fmSignal * TWO_POW_64);
    double circularVector = phaseAccu2 / TWO_POW_64 * TWO_PI;
    double lsinLo = std::sin(circularVector);
    double lcosLo = std::cos(circularVector);
    // Calculating phase steps from frequency and sample rate
    phaseAccu2 += static_cast<uint64_t>(phaseIncrement);
    return AudioCodec::IqModulator(lsinLo, lcosLo);
}

// Phase Modulator
double AudioCodec::pModulator(double pmSignal){
    double circularVector = TWO_PI * pmSignal / 2;
    return AudioCodec::IqModulator(std::sin(circularVector), std::cos(circularVector));
}

// Universal Modulator
double AudioCodec::uModulator (const double amSignal, const double fmSignal, const double pmSignal, const double fmDeviation){
    int64_t phaseIncrement = std::llround(fmDeviation / audioSampleRate * fmSignal * TWO_POW_64);
    double circularVector = (phaseAccu3 / TWO_POW_64 + pmSignal / 2)* TWO_PI;
    double lsinLo = std::sin(circularVector);
    double lcosLo = std::cos(circularVector);
    // Calculating phase steps from frequency and sample rate
    phaseAccu3 += static_cast<uint64_t>(phaseIncrement);
    return AudioCodec::IqModulator(lsinLo, lcosLo) * amSignal;
}

void AudioCodec::generateWave(const double frequency, const double amplidute, const double phase, const uint32_t cycles){
    uint64_t cycleCounter = std::round(audioSampleRate /  frequency * cycles); // sampleRate
    for (uint64_t i = 0; i < cycleCounter; i++)
    {
        masterOscillator(frequency);
        audioStream.push_back(uModulator(amplidute, 0.0, phase, 0.0));
    }
    return;
}

void AudioCodec::resetPhase(){
    phaseAccu1 = 0;
    phaseAccu2 = 0;
    phaseAccu3 = 0;
};

float AudioCodec::getSinLo(){
    return sinLo;
};

float AudioCodec::getCosLo(){
    return cosLo;
};

void AudioCodec::generateSilence(const double duration){
    uint64_t cycleCounter = std::round(audioSampleRate * duration);
    for (uint64_t i = 0; i < cycleCounter; i++)
    {
        audioStream.push_back(0.0f);
    }
    return;
}