// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <iostream>
#include <fstream>
#include <cstdint>
#include <chrono>
#include <thread>
#include <cmath>

#include "MessageHandler.h"

//---------------------------------------------------------------------------------
// wavFileHandling
//
// Class provide handling of .wav file, create file Header and write data stream
//---------------------------------------------------------------------------------
//
class wavFileHandler {
    std::ofstream& audioFile;
    std::string path;
    int sampleRate, bitDepth, blockAlign, uint8_tRate, prePosData, postPosData;
    int maxByteValue, minByteValue;
    uint32_t byteRate;
public:
    wavFileHandler(std::ofstream&, const std::string, int, int);
    void configFile();
    void writeToFile(int, int);
    void closeFile();
    int getSampleRate();
    int getBlockAlign();
    int getByteRate();
    int getMaxByteValue();
    int getMinByteValue();
    int getDuration();
    void transferData(int);
};

//---------------------------------------------------------------------------------
// ProcessAudio
//
// Class provide low level communication on a physical interface. The class handles
// interface configuration, reset routine, bit bang and uint8_t communication.
//---------------------------------------------------------------------------------
//
class ProcessAudio {
private:
    int sampleRate;
protected:
    wavFileHandler& FileHandler_;                // pointer to binded interface
public:
    ProcessAudio(wavFileHandler&);
    void processCycles(int, int);
    bool evenOddByte(uint8_t);
    void encodeBit(bool);
    void encodeBitMPF(bool);
    void encodeBitKIM1(bool);
    void encodeByte(uint8_t);
    void encodeByteMPF(uint8_t);
    void encodeByteKIM1(uint8_t);
    void encodeHexKIM1(uint8_t);
    void encodeBitLC80(bool);
    void encodeByteLC80(uint8_t);
};