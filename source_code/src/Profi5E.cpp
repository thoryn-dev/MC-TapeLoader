// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "Profi5E.h"

Profi5E::Profi5E(AudioCodec& audioCodec, std::vector<uint8_t>& dataStream) : audioCodec(audioCodec), dataStream(dataStream) {}

Profi5E::~Profi5E() {}

void Profi5E::SendData(int programNumber, uint16_t startAddress, uint16_t endAddress, uint16_t numberOfBytes){
    // Insert preamble without signal
    audioCodec.generateSilence(1);
    // Generate lead sync sequence 1 kHz with 7000 cycles
    audioCodec.generateWave(1000.0, 1, 0.0, 7000);
    // Send program number (low byte send first)
    encodeByte(programNumber & 0xFF);
    encodeByte(programNumber >> 8);
    // Short termination cycle
    audioCodec.generateWave(3000.0, 1.0, 0.0, 4);  
    // Generate middle sync sequence 2 kHz with 5400 cycles  
    audioCodec.generateWave(2000.0, 1.0, 0.0, 5400);
    // Send memory start address (low byte send first)
    encodeByte(startAddress & 0xFF);
    encodeByte(startAddress >> 8);
    // Send memory end address (low byte send first)
    encodeByte(endAddress & 0xFF);
    encodeByte(endAddress >> 8);
    // Send data block from hex file
    for (int i = 0; i < numberOfBytes; i++) {
        encodeByte(dataStream.at(i));
    }
    // Short termination cycle
    audioCodec.generateWave(3000.0, 1.0, 0.0, 4); 
    // Generate end sync sequence 2 kHz with 2700 cycles
    audioCodec.generateWave(2000.0, 1.0, 0.0, 2700);
    // Insert epilogue without signal
    audioCodec.generateSilence(1);
}

void Profi5E::encodeBit(bool inBit) {
    if (inBit == false) {
        audioCodec.generateWave(3000.0, 1.0, 0.0, 6);
    }
    else if (inBit == true) {
        audioCodec.generateWave(2000.0, 1.0, 0.0, 4);
    }
}

void Profi5E::encodeByte(uint8_t inByte) {
    bool bitStream = false;
    bool parity;
    parity = evenOddByte(inByte);
    encodeBit(0);
    for (int i = 0; i < 8; i++) {
        bitStream = inByte & 0b00000001;
        encodeBit(bitStream);
        inByte = inByte >> 1;
    }
    encodeBit(parity);
    encodeBit(1);
    encodeBit(1);
}

bool Profi5E::evenOddByte(uint8_t inByte) {
    bool parity = true;
    while (inByte)
    {
        parity = !parity;
        inByte = inByte & (inByte - 1);
    }
    return parity;
}