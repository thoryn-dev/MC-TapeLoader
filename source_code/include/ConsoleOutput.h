// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <string>
#include <string_view>
#include <cstdint>
#include <iostream>
#include <format>
#include <chrono>
#include <thread>
#include <array>

class ConsoleOutput {
private:

public:
    // Message types for command line output
    enum class MessageType : uint8_t {
        isError   = 0, // Standard 'error' tag for IDE problem matcher recognition
        isWarning = 1, // Standard 'warning' tag for IDE problem matcher recognition
        isInfo    = 2, // Standard 'info' tag for IDE problem matcher recognition
        isMessage = 3, // General messages only in the terminal
        isData    = 4  // Tag for returned data such as hex file metadata
    };
    ConsoleOutput();  // Constructor
    ~ConsoleOutput(); // Destructor
    void sendMessage(std::string_view, uint32_t, uint32_t, MessageType, std::string_view);
    void progressBar(const int);
};

class TapeLoaderFault : public std::exception {
public:
    const char* what() const noexcept override {
        return "";
    }
};

extern ConsoleOutput msgHandler; // Make the instance known to all files that include this header.