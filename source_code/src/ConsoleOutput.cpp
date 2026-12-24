// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "ConsoleOutput.h"

ConsoleOutput msgHandler;

ConsoleOutput::ConsoleOutput() {}  // Constructor
ConsoleOutput::~ConsoleOutput() {} // Destructor

void ConsoleOutput::sendMessage(std::string_view fileName, uint32_t rowNumber, uint32_t columnNumber, ConsoleOutput::MessageType messageType, std::string_view messageText) {
    std::string outMessage;
    outMessage.clear();
    outMessage.append("[");
    outMessage.append(fileName); // Eventualy use formater function
    outMessage.append("]:(" + std::to_string(rowNumber) + ")(" + std::to_string(columnNumber) + "):");
    switch (messageType) {
    case MessageType::isError:
        outMessage.append("error:");
        break;
    case MessageType::isWarning:
        outMessage.append("warning:");
        break;
    case MessageType::isInfo:
        outMessage.append("info:");
        break;
    case MessageType::isMessage:
        outMessage.append("message:");
        break;
    case MessageType::isData:
        outMessage.append("data:");
        break;
    default:
        break;
    }
    outMessage.append(messageText);
    outMessage.append("\n");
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