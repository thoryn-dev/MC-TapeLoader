// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "AudioParser.h"

//---------------------------------------------------------------------------------
// Class wavFileHandler
//---------------------------------------------------------------------------------
//
//---------------------------------------------------------------------------------
// Class Constructor
//
// parameter 1 - filestream (ofstream)
// parameter 2 - audio sample rate
// parameter 3 - audio bit depth
//
wavFileHandler::wavFileHandler(std::ofstream& file, const std::string path, int rate, int depth) : audioFile(file), path(path), sampleRate(rate), bitDepth(depth) {
    prePosData = 0;
    postPosData = 0;
    blockAlign = bitDepth / 8;
    byteRate = sampleRate * bitDepth / 8;
    minByteValue = 0;
    if (bitDepth == 8) {                           // calculate Byte Value limits
        maxByteValue = pow(2, bitDepth) - 1;       // 8 bit uses unsigned range
        minByteValue = 0;
    }
    else {
        maxByteValue = pow(2, bitDepth) / 2 - 1;   // Other resolutions uses signed range
        minByteValue = pow(2, bitDepth) / -2;
    }
    audioFile.open(path, std::ios::binary);   // Open .wav file
    if (!audioFile.is_open()) {
        msgHandler.sendMessage(path, 0, 0, MessageHandler::MessageType::isError,"Could not output WAV file or path does not exist!");
    }
}

void wavFileHandler::configFile() {
    // File header
    audioFile << "RIFF";                       // "RIFF" lable
    audioFile << "----";                       // Placeholder for size value of RIFF chunck
    audioFile << "WAVE";                       // "WAVE" lable
    // Format chunk
    audioFile << "fmt ";                       // "fmt " lable (space after "fmt" is necessary)
    writeToFile(16, 4);                        // Size of "ftm"-header
    writeToFile(1, 2);                         // Compression code (1=PCM)
    writeToFile(1, 2);                         // Number of channels (1=Mono)
    writeToFile(sampleRate, 4);                // Sample rate
    writeToFile(byteRate, 4);                  // Byte rate
    writeToFile(blockAlign, 2);                // Block align
    writeToFile(bitDepth, 2);                  // Bit depth
    // Data chunk
    audioFile << "data";                       // Label data indicates beginning data section
    audioFile << "----";                       // Placeholder for size value of data bock
    prePosData = audioFile.tellp();            // Store position after header to calculate size later
}

void wavFileHandler::writeToFile(int value, int size) {
    audioFile.write(reinterpret_cast<const char*> (&value), size);
}

void wavFileHandler::closeFile() {
    // Calculating file length of data and file and save in WAV Header
    postPosData = audioFile.tellp();           // Store position after data to calculate size
    audioFile.seekp(prePosData - 4);           // Go to startposition of data block
    writeToFile(postPosData - prePosData, 4);  // Write data block size to placeholder
    audioFile.seekp(4, std::ios::beg);
    writeToFile(postPosData - 8, 4);           // Write file size to RIFF-header
    audioFile.close();                         // Close WAV File
}

// Give back Duration of Audio Playback
//
// ToDo: Zeit als float f�r Kommastelle
int wavFileHandler::getDuration() {
    return (postPosData - prePosData) / byteRate;
}

int wavFileHandler::getSampleRate() {
    return sampleRate;
}
int wavFileHandler::getBlockAlign() {
    return blockAlign;
}
int wavFileHandler::getByteRate() {
    return byteRate;
}
int wavFileHandler::getMaxByteValue() {
    return maxByteValue;
}
int wavFileHandler::getMinByteValue() {
    return minByteValue;
}

void wavFileHandler::transferData(int duration) {
    std::cout << "                                            | 100%\r";
    std::cout << "0% |";
    for (int i = 0; i < 40; i++) {
        std::cout << "#" << std::flush;
        //std::cout << "#";
        std::this_thread::sleep_for(std::chrono::milliseconds(1000 * (duration + 1) / 40));
    }
    std::cout << "\n";
}

ProcessAudio::ProcessAudio(wavFileHandler& intface) : FileHandler_(intface) {
    sampleRate = FileHandler_.getSampleRate();
}

//---------------------------------------------------------------------------------
// processCycles
//
// parameter 1 - frequency
// parameter 2 - number of Cycles to create
//
void ProcessAudio::processCycles(int freq, int cycles) {
    int blockSize = FileHandler_.getBlockAlign();
    int halfCycle = sampleRate / freq / 2;
    int maxByteValue = FileHandler_.getMaxByteValue();
    int minByteValue = FileHandler_.getMinByteValue();
    // Create Frequency
    for (int iCycles = 0; iCycles < cycles; iCycles++) {
        for (int i = 0; i < halfCycle; i++) {
            FileHandler_.writeToFile(maxByteValue, blockSize);
        }
        for (int i = 0; i < halfCycle; i++) {
            FileHandler_.writeToFile(minByteValue, blockSize);
        }
    }
}

//---------------------------------------------------------------------------------
// processCycles
//
// parameter 1 - frequency
// parameter 2 - number of Cycles to create
//
bool ProcessAudio::evenOddByte(uint8_t inByte) {
    bool parity = true;
    while (inByte)
    {
        parity = !parity;
        inByte = inByte & (inByte - 1);
    }
    return parity;
}

//---------------------------------------------------------------------------------
// processCycles
//
// parameter 1 - uint8_t to test of parity
//
void ProcessAudio::encodeBit(bool inBit) {
    if (inBit == true) {
        processCycles(2000, 4);
    }
    else if (inBit == false) {
        processCycles(3000, 6);
    }
}

//---------------------------------------------------------------------------------
// encodeByte
//
// parameter 1 - uint8_t to be send
//
void ProcessAudio::encodeByte(uint8_t inByte) {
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

//---------------------------------------------------------------------------------
// processCycles MPF-1 **
//
// parameter 1 - uint8_t to test of parity
//
void ProcessAudio::encodeBitMPF(bool inBit) {
    if (inBit == true) {
        processCycles(2000, 4);
        processCycles(1000, 4);
    }
    else if (inBit == false) {
        processCycles(2000, 8);
        processCycles(1000, 2);
    }
}

//---------------------------------------------------------------------------------
// encodeByte MPF-1 **
//
// parameter 1 - uint8_t to be send
//
void ProcessAudio::encodeByteMPF(uint8_t inByte) {
    bool bitStream = false;
    encodeBitMPF(0);
    for (int i = 0; i < 8; i++) {
        bitStream = inByte & 0b00000001;
        encodeBitMPF(bitStream);
        inByte = inByte >> 1;
    }
    encodeBitMPF(1);
}

//---------------------------------------------------------------------------------
// processCycles KIM-1 **
//
// parameter 1 - uint8_t to test of parity
//
void ProcessAudio::encodeBitKIM1(bool inBit) {
    if (inBit == true) {
        processCycles(3650, 9);
        processCycles(2439, 12);
    }
    else if (inBit == false) {
        processCycles(3650, 18); // 3700 measured: 3650
        processCycles(2439, 6);  // 2400 measured: 2439
    }
}

//---------------------------------------------------------------------------------
// encodeByte KIM-1 **
//
// parameter 1 - uint8_t to be send
//
void ProcessAudio::encodeHexKIM1(uint8_t inByte) {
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
        encodeBitKIM1(bitStream);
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
        encodeBitKIM1(bitStream);
        lByte = lByte >> 1;
    }
}




void ProcessAudio::encodeByteKIM1(uint8_t inByte) {
    bool bitStream = false;
    for (int i = 0; i < 8; i++) {
        bitStream = inByte & 0b00000001;
        encodeBitKIM1(bitStream);
        inByte = inByte >> 1;
    }
}
//---------------------------------------------------------------------------------
// processCycles LC-80 **
//
// parameter 1 - uint8_t to test of parity
//
void ProcessAudio::encodeBitLC80(bool inBit) {
    if (inBit == true) {
        processCycles(2000, 6);
        processCycles(1000, 6);
    }
    else if (inBit == false) {
        processCycles(2000, 12);
        processCycles(1000, 3);
    }
}
//---------------------------------------------------------------------------------
// encodeByte LC-80 **
//
// parameter 1 - uint8_t to be send
//
void ProcessAudio::encodeByteLC80(uint8_t inByte) {
    bool bitStream = false;
    encodeBitLC80(0);
    for (int i = 0; i < 8; i++) {
        bitStream = inByte & 0b00000001;
        encodeBitLC80(bitStream);
        inByte = inByte >> 1;
    }
    encodeBitLC80(1);
}