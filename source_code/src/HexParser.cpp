// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "HexParser.h"

using namespace std;

//---------------------------------------------------------------------------------
// constructor for clsss "hexFileHandler"
//
// parameter 1 - filestream opened hex file
//
hexFileHandler::hexFileHandler(ifstream& file) : hexFile(file) {
    hexFile.open("data.hex");
    if (hexFile.fail() == true) {
        cout << "Error: could not open hex-file!\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(4000));
        exit(1);
    }
}

uint16_t hexFileHandler::getDataType() {
    return fileDataType;
}

uint16_t hexFileHandler::getStartAddress() {
    return startAddr;
}

uint16_t hexFileHandler::getEndAddress() {
    return endAddr;
}
//---------------------------------------------------------------------------------
// Return data length in current Row
//
// return - numbers of data in row
//
uint16_t hexFileHandler::getAbsDataLen() {
    return dataBuffer.size();
}

//---------------------------------------------------------------------------------
// read data from single row
//
// parameter 1 - number of row (1...n)
// 
// return - absolut Number of data in buffer
//
bool hexFileHandler::verifyChecksum() {
    uint8_t checkSum = 0;
    
    for (int i = 0; i < (rowByteCount + 4); i++) {
        checkSum += rowData[i];
    }
    checkSum = ~checkSum + 1;

    if (rowData[(rowByteCount + 4)] == checkSum) return 1;
    return 0;
}

/*
* read data record
* 
* return 0 - data record read succsessful
* return x - no data record found (x = position of fault in hex file)
*/
uint16_t hexFileHandler::readRecord() {
    char asciiData[3];
    int i = 0;
    hexFile.clear();
    hexFile.seekg(actualPos);
    hexFile.get(asciiData, 2);
    if (asciiData[0] != 58) return 1; // check if ":" is at beginn of row
    do  {
        actualPos = hexFile.tellg();
        hexFile.get(asciiData, 3);
        rowData[i] = strtol(asciiData, NULL, 16);
        i++;
        
    } while (asciiData[0] != 0x00);
    actualPos += 2;
    return 0;

    
}

/*
* parse data record of hex file
* 
* return 1 - end of file
*
*/
bool hexFileHandler::parseRecord() {
    if (readRecord()) {
        cout << "Error: No dataset found in hex-file on position: " << actualPos + 1 << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(4000));
        exit(1);
    }
    rowDataType = rowData[3];                       // Store row data type
    rowByteCount = rowData[0];                      // Store row number of data bytes
    rowStartAddr = rowData[1] * 256 + rowData[2];   // Store row start address
    rowEndAddr = rowStartAddr + rowByteCount;       // Store row end address

    if (actualPos == (rowByteCount * 2 + 13)) {
        fileDataType = rowByteCount;                // Store first row data type
        startAddr = rowStartAddr;                   // Store first row start address
    }

    if (rowDataType == 1)return true;               // reached end of file

    absByteCount += rowByteCount;
    endAddr = rowEndAddr - 1;
    
    if (verifyChecksum() == 0) {                    // calculate Cecksum 
        cout << "Error: hex-file checksum error on position: " << actualPos - 3;
        std::this_thread::sleep_for(std::chrono::milliseconds(4000));
        exit(1);
    }
        
    uint16_t relAddr = rowStartAddr - startAddr;
    for (int i = 0; i < rowByteCount; i++) {        // push data into buffer
            dataBuffer.push_back(rowData[i + 4]);
    }
    return false;
}


//---------------------------------------------------------------------------------
// read hole data from .hex file to buffer array
//
// parameter 1 - number of row (0...n)
// 
// return - absolut Number of data in buffer
//
uint16_t hexFileHandler::parseFile() {
    bool endOfFile = false;
    do
    {
        endOfFile = parseRecord();
    } while (!endOfFile);
    return 0;
}

uint8_t hexFileHandler::getData(uint16_t byteNumber) {
    return dataBuffer[byteNumber];
}