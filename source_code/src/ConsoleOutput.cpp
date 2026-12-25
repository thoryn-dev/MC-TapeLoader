// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "ConsoleOutput.h"

ConsoleOutput msgHandler;

ConsoleOutput::ConsoleOutput() {}  // Constructor
ConsoleOutput::~ConsoleOutput() {} // Destructor

void ConsoleOutput::sendMessage(std::string_view fileName, uint32_t rowNumber, uint32_t columnNumber, ConsoleOutput::MessageType messageType, std::string_view messageText) {
    constexpr std::array<std::string_view, 5> typeText{"error", "warning", "info", "message", "data"};
    std::string outMessage;
    outMessage = std::format("[{}]:({})({}):{}:{}\n", fileName, rowNumber, columnNumber, typeText[static_cast<uint8_t>(messageType)], messageText);
    if(messageType == MessageType::isData){
        std::cout << outMessage;
    }else{
        std::cerr << outMessage;
    }
    if (messageType == MessageType::isError){
        throw TapeLoaderFault{}; // If message is an error the TapeLoader will be quit
    }
}

void ConsoleOutput::progressBar(const int duration) {
    constexpr int plotPoints = 25;
    std::cerr << "0%";
    for (int i = 0; i < plotPoints; i++) {
        std::cerr << "." << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000 * (duration + 1) / plotPoints));
    }
    std::cerr << "100%\n";
}