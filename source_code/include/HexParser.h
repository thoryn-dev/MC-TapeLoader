// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <thread>
#include <cstdint>
#include <string>

#include "MessageHandler.h"

class hexFileHandler {
    std::ifstream& hexFile;
    std::vector<uint8_t> rowData;
    std::vector<uint8_t> dataBuffer;
    std::string asciiRowData;
    std::string path;

    uint16_t rowStartAddr = 0, rowEndAddr = 0, rowDataType = 0, rowByteCount = 0;
    uint16_t startAddr = 0, endAddr = 0, absByteCount = 0, fileDataType = 0;
    size_t lineNumber = 0;
    bool hasStartAddr = false;

public:
    explicit hexFileHandler(std::ifstream&, const std::string);
    bool readRecord();
    bool parseRecord(bool& endOfFile);
    bool verifyChecksum() const;
    uint16_t getDataType() const;
    uint16_t getStartAddress() const;
    uint16_t getEndAddress() const;
    uint16_t getAbsDataLen() const;
    uint16_t parseFile();
    uint8_t getData(uint16_t byteNumber) const;
};