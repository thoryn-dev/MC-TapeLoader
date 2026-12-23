// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "HexParser.h"

hexFileHandler::hexFileHandler(std::ifstream& file, const std::string path) : hexFile(file), path(path) {
    hexFile.open(path, std::ios::in);
    if (!hexFile.is_open()) {
        msgHandler.sendMessage(path, 0, 0, MessageHandler::MessageType::isError,"Could not open HEX-file or path does not exist!");
    }
}

uint16_t hexFileHandler::getDataType() const {
    return fileDataType;
}

uint16_t hexFileHandler::getStartAddress() const {
    return startAddr;
}

uint16_t hexFileHandler::getEndAddress() const {
    return endAddr;
}

uint16_t hexFileHandler::getAbsDataLen() const {
    return static_cast<uint16_t>(dataBuffer.size());
}

bool hexFileHandler::verifyChecksum() const {
    if (rowData.size() < 5) return false;
    size_t totalBytes = rowData.size();
    uint8_t sum = 0;
    for (size_t i = 0; i < totalBytes - 1; ++i) {
        sum = static_cast<uint8_t>(sum + rowData[i]);
    }
    uint8_t expectedChecksum = static_cast<uint8_t>((~sum) + 1);
    return rowData[totalBytes - 1] == expectedChecksum;
}

bool hexFileHandler::readRecord() {
    while (getline(hexFile, asciiRowData)) {
        ++lineNumber;

        // Remove Windows CR at the end of the line
        if (!asciiRowData.empty() && asciiRowData.back() == '\r') {
            asciiRowData.pop_back();
        }

        // Skip blank lines
        if (asciiRowData.empty()) {
            continue;
        }

        if (asciiRowData[0] != ':') {
            msgHandler.sendMessage(path, lineNumber, 0, MessageHandler::MessageType::isError,"Missing ':' at start of record.");
        }

        size_t hexChars = asciiRowData.size() - 1;
        if (hexChars < 10 || (hexChars % 2) != 0) {
            msgHandler.sendMessage(path, lineNumber, 0, MessageHandler::MessageType::isError,"Invalid HEX record length.");
        }

        size_t byteCountTotal = hexChars / 2;
        rowData.clear();
        rowData.reserve(byteCountTotal);

        try {
            for (size_t i = 0; i < byteCountTotal; ++i) {
                std::string byteStr = asciiRowData.substr(1 + i * 2, 2);
                unsigned long val = std::stoul(byteStr, nullptr, 16);
                rowData.push_back(static_cast<uint8_t>(val));
            }
        } catch (...) {
            msgHandler.sendMessage(path, lineNumber, 0, MessageHandler::MessageType::isError,"Invalid HEX characters.");
        }

        // Check if the number of bytes matches the line length
        uint8_t declaredDataBytes = rowData[0];
        if (byteCountTotal != static_cast<size_t>(declaredDataBytes) + 5) {
            msgHandler.sendMessage(path, lineNumber, 0, MessageHandler::MessageType::isError,"Byte count mismatch.");
        }
        return true;
    }
    return false;
}

bool hexFileHandler::parseRecord(bool& endOfFile) {
    endOfFile = false;

    if (!readRecord()) {
        if (hexFile.eof()) {
            // If a HEX file ends without an explicit :...01... EOF record
            endOfFile = true;
            return true;
        }
        msgHandler.sendMessage(path, lineNumber, 0, MessageHandler::MessageType::isError,"No valid dataset found in hex-file.");
    }

    if (!verifyChecksum()) {
        msgHandler.sendMessage(path, lineNumber, 0, MessageHandler::MessageType::isError,"HEX-file checksum error.");
    }

    rowByteCount = rowData[0];
    rowStartAddr = static_cast<uint16_t>((rowData[1] << 8) | rowData[2]);
    rowDataType  = rowData[3];
    rowEndAddr   = static_cast<uint16_t>(rowStartAddr + rowByteCount);

    if (rowDataType == 1) { // End of File Record
        endOfFile = true;
        return true;
    }

    if (rowDataType == 0) { // Data Record
        if (!hasStartAddr) {
            fileDataType = rowDataType;
            startAddr = rowStartAddr;
            hasStartAddr = true;
        }

        absByteCount = static_cast<uint16_t>(absByteCount + rowByteCount);
        endAddr = static_cast<uint16_t>(rowEndAddr - 1);

        for (uint16_t i = 0; i < rowByteCount; ++i) {
            dataBuffer.push_back(rowData[4 + i]);
        }
    }

    return true;
}

uint16_t hexFileHandler::parseFile() {
    bool endOfFile = false;
    while (!endOfFile) {
        parseRecord(endOfFile);
    }
    return getAbsDataLen();
}

uint8_t hexFileHandler::getData(uint16_t byteNumber) const {
    return dataBuffer.at(byteNumber);
}