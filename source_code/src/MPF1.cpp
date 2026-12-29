// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "MPF1.h"

MPF1::MPF1(AudioCodec& audioCodec, std::vector<uint8_t>& dataStream) : audioCodec(audioCodec), dataStream(dataStream) {}

MPF1::~MPF1() {}

void MPF1::SendData(int programNumber, uint16_t startAddress, uint16_t endAddress, uint16_t numberOfBytes){
    uint8_t chksum = 0;
    // Insert preamble without signal
    audioCodec.generateSilence(1);
    // Generate lead sync sequence 1 kHz with 4000 cycles
    audioCodec.generateWave(1000.0, 1, 0.0, 4000);
    // Send program number (low byte send first)
    encodeByte(programNumber & 0xFF);      // Program number (low byte)
    encodeByte(programNumber >> 8);        // Program number (high byte)
    // Send memory start address (low byte send first)
    encodeByte((startAddress & 0xFF));  // Memory start address
    encodeByte((startAddress >> 8));
    // Send memory end address (low byte send first)
    encodeByte((endAddress & 0xFF));    // Memory end address
    encodeByte((endAddress >> 8));
    // Send Checksum (calculation CheckSum8 Modulo 256)
    chksum = (programNumber & 0xFF) +                // Checksum calculation (CheckSum8 Modulo 256)
             (programNumber >> 8) +
             (startAddress & 0xFF) +
             (startAddress >> 8) +
             (endAddress & 0xFF) +
             (endAddress >> 8);
    encodeByte(chksum);
    // Generate middle sync sequence 2 kHz with 4000 cycles
    audioCodec.generateWave(2000.0, 1.0, 0.0, 4000); 
    // Send data block from hex file
    for (int i = 0; i < numberOfBytes; i++) {
        encodeByte(dataStream.at(i));
    }
    // Generate end sync sequence 2 kHz with 4000 cycles
    audioCodec.generateWave(2000.0, 1.0, 0.0, 4000);
    // Insert epilogue without signal
    audioCodec.generateSilence(1);
}

void MPF1::encodeBit(bool inBit) {
    if (inBit == false) {
        audioCodec.generateWave(2000.0, 1, 0.0, 8);
        audioCodec.generateWave(1000.0, 1, 0.0, 2);
    }
    else if (inBit == true) {
        audioCodec.generateWave(2000.0, 1, 0.0, 4);
        audioCodec.generateWave(1000.0, 1, 0.0, 4);
    }
}

void MPF1::encodeByte(uint8_t inByte) {
    bool bitStream = false;
    encodeBit(0);
    for (int i = 0; i < 8; i++) {
        bitStream = inByte & 0b00000001;
        encodeBit(bitStream);
        inByte = inByte >> 1;
    }
    encodeBit(1);
}

bool MPF1::evenOddByte(uint8_t inByte) {
    bool parity = true;
    while (inByte)
    {
        parity = !parity;
        inByte = inByte & (inByte - 1);
    }
    return parity;
}