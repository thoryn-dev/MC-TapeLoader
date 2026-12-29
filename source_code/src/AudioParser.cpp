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
        maxByteValue = (pow(2, bitDepth) - 1)/10;       // 8 bit uses unsigned range
        minByteValue = 0;
    }
    else {
        maxByteValue = pow(2, bitDepth) / 2 - 1;   // Other resolutions uses signed range
        minByteValue = pow(2, bitDepth) / -2;
    }
    audioFile.open(path, std::ios::binary);   // Open .wav file
    if (!audioFile.is_open()) {
        msgHandler.sendMessage(path, 0, 0, ConsoleOutput::MessageType::isError,"Could not output WAV file or path does not exist!");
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

