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

using namespace std;

class hexFileHandler {
	ifstream& hexFile;
	uint16_t rowData[22], actualPos = 0, rowStartAddr = 0, rowEndAddr = 0, rowDataType = 0, rowByteCount = 0;
	uint16_t  startAddr = 0, endAddr = 0, absByteCount = 0, fileDataType = 0;
	vector<char> binDataBuffer;
	vector<uint8_t> dataBuffer;

	string asciiRowData;
public:
	hexFileHandler(ifstream&);
	uint16_t readRecord();
	bool parseRecord();
	bool verifyChecksum();
	uint16_t getDataType();
	uint16_t getStartAddress();
	uint16_t getEndAddress();
	uint16_t getAbsDataLen();
	uint16_t parseFile();
	uint8_t getData(uint16_t);
};