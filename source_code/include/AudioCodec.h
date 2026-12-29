// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <stdint.h>
#include <vector>
#include <numbers>
#include <cmath>

class AudioCodec {
    private:
        std::vector<float>& audioStream;
        int audioSampleRate;
        int audioResolution;
        double amplitude = 1.0;
        double sinLo = 0;
        double cosLo = 0;
        uint64_t phaseAccu1 = 0;    // Phase accumulator nc oscillator
        uint64_t phaseAccu2 = 0;    // Phase accumulator fModulator
        uint64_t phaseAccu3 = 0;    // Phase accumulator fModulator        
    public:
        AudioCodec(std::vector<float>&, const int, const int);
        ~AudioCodec();
        void masterOscillator(const double);
        void setMaximumAmplitude(const double);
        double IqModulator(double, double);
        double aModulator(double);
        double fModulator(double, double);
        double pModulator(double);
        double uModulator (const double, const double, const double, const double);
        void generateWave(const double, const double, const double, const uint32_t);
        void generateSilence(const double);

        void resetPhase();
        float getSinLo();
        float getCosLo();
};