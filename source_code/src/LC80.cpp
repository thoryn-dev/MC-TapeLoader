// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "LC80.h"

LC80::LC80(AudioCodec& audioCodec, std::vector<uint8_t>& dataStream) : audioCodec(audioCodec), dataStream(dataStream) {}

LC80::~LC80() {}

void LC80::SendData(int programNumber, uint16_t startAddress, uint16_t endAddress, uint16_t numberOfBytes){
    uint8_t chksum = 0;
    // Insert preamble without signal
    audioCodec.generateSilence(1);
    // Generate lead sync sequence 1 kHz with 7000 cycles
    audioCodec.generateWave(1000.0, 1, 0.0, 4000);
    // Send program number (low byte send first)
    encodeByte(programNumber & 0xFF);
    encodeByte(programNumber >> 8);
    // Send memory start address (low byte send first)
    encodeByte((startAddress & 0xFF));
    encodeByte((startAddress >> 8));
    // Send memory end address (low byte send first)
    encodeByte(((endAddress + 1) & 0xFF));
    encodeByte(((endAddress + 1) >> 8));
    // Send Checksum (calculation CheckSum8 Modulo 256)
    for (int i = 0; i < numberOfBytes; i++) {
        // The variable must be uint8_t, or, if the data type is larger,
        // the calculation must end with chksum = chksum & 0xFF; (modulo 256).
        chksum += dataStream.at(i);  
    }
    msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Checksum of data block: 0x{:X}", chksum));
    encodeByte(chksum);
    // Generate middle sync sequence 2 kHz with 4000 cycles 
    audioCodec.generateWave(2000.0, 1, 0.0, 4000);
    // Send data block from hex file
    for (int i = 0; i < numberOfBytes; i++) {     // Programm data
        encodeByte(dataStream.at(i));
    }
    // Generate end sync sequence 2 kHz with 2700 cycles
    audioCodec.generateWave(2000.0, 1.0, 0.0, 4000);
    // Insert epilogue without signal
    audioCodec.generateSilence(1);
}

void LC80::encodeBit(bool inBit) {
    if (inBit == false) {
        audioCodec.generateWave(2000.0, 1.0, 0.0, 12);
        audioCodec.generateWave(1000.0, 1.0, 0.0, 3);
    }
    else if (inBit == true) {
        audioCodec.generateWave(2000.0, 1.0, 0.0, 6);
        audioCodec.generateWave(1000.0, 1.0, 0.0, 6);
    }
}

void LC80::encodeByte(uint8_t inByte) {
    bool bitStream = false;
    encodeBit(0);
    for (int i = 0; i < 8; i++) {
        bitStream = inByte & 0b00000001;
        encodeBit(bitStream);
        inByte = inByte >> 1;
    }
    encodeBit(1);
}

bool LC80::evenOddByte(uint8_t inByte) {
    bool parity = true;
    while (inByte)
    {
        parity = !parity;
        inByte = inByte & (inByte - 1);
    }
    return parity;
}