// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "KIM1.h"

KIM1::KIM1(AudioCodec& audioCodec, std::vector<uint8_t>& dataStream) : audioCodec(audioCodec), dataStream(dataStream) {}

KIM1::~KIM1() {}

void KIM1::SendData(int programNumber, uint16_t startAddress, uint16_t endAddress, uint16_t numberOfBytes){
    uint8_t checksum = 0;
    // Insert preamble without signal
    audioCodec.generateSilence(1);
    // Generate lead sync sequence by sending 0x16 100 times
    for (int i = 0; i < 100; i++) {
        encodeByte(0x16);
    }
    // Termination character '*' (0x2A)
    encodeByte(0x2A);
    // Send program number (low byte send first)
    encodeHex(programNumber);
    // Send memory start address (low byte send first)
    encodeHex((startAddress & 0xFF));
    encodeHex((startAddress >> 8));
    // Send memory end address (low byte send first)
    encodeHex((endAddress & 0xFF));
    encodeHex((endAddress >> 8));
    // Send data block from hex file
    for (int i = 0; i < numberOfBytes; i++) {
        encodeHex(dataStream.at(i));
        checksum += dataStream.at(i);
    }
    // Termination character for datablock '/' (0x2F)
    encodeByte(0x2F);
    // Send Checksum (calculation CheckSum8 Modulo 256)
    checksum = checksum +
               programNumber +
               (startAddress & 0xFF) +
               (startAddress >> 8) +
               (endAddress & 0xFF) +
               (endAddress >> 8) - 1;
    encodeByte(checksum & 0x00FF);
    encodeByte(checksum & 0xFF00);
    // Send end two snych characters 'EOT' (0x04)
    encodeByte(0x04);
    encodeByte(0x04);
    // Insert epilogue without signal
    audioCodec.generateSilence(1);
}

void KIM1::encodeBit(bool inBit) {
    if (inBit == false) {
        audioCodec.generateWave(3623.188, 1.0, 0.0, 18); // 3623.188 Hz = 1 / (2,484 ms / 9 cycles)
        audioCodec.generateWave(2415.459, 1.0, 0.0, 6);  // 2415.459 Hz = 1 / (2,484 ms / 6 cycles)
    }
    else if (inBit == true) {
        audioCodec.generateWave(3623.188, 1.0, 0.0, 9);  // 3623.188 Hz = 1 / (2,484 ms / 9 cycles)
        audioCodec.generateWave(2415.459, 1.0, 0.0, 12); // 2415.459 Hz = 1 / (2,484 ms / 6 cycles)
    }
}

void KIM1::encodeByte(uint8_t inByte) {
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

void KIM1::encodeHex(uint8_t inByte) {
    bool bitStream = false;
    // Extract upper half uint8_t and convert in ASCII
    uint8_t hByte = inByte;
    hByte = hByte >> 4;
    hByte = hByte & 0b00001111;
    if (hByte >= 10) {
        hByte += 55;
    }
    else {
        hByte += 48;
    }
    // Send upper uint8_t
    for (int i = 0; i < 8; i++) {
        bitStream = hByte & 0b00000001;
        encodeBit(bitStream);
        hByte = hByte >> 1;
    }
    // Extract lower half uint8_t and convert in ASCII
    uint8_t lByte = inByte;
    lByte = lByte & 0b00001111;
    if (lByte >= 10) {
        lByte += 55;
    }
    else {
        lByte += 48;
    }
    // Send lower uint8_t
    for (int i = 0; i < 8; i++) {
        bitStream = lByte & 0b00000001;
        encodeBit(bitStream);
        lByte = lByte >> 1;
    }
}

bool KIM1::evenOddByte(uint8_t inByte) {
    bool parity = true;
    while (inByte)
    {
        parity = !parity;
        inByte = inByte & (inByte - 1);
    }
    return parity;
}