// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <string>
#include <cstdint>
#include <string_view>
#include <initializer_list>

class CommandLine {
public:
	enum class CheckCommandStatus : uint8_t {
        ValueValid 			 = 0,
		ValueInvalid         = 1,
	    NoParameter		 = 2
    };
	CommandLine(int, char**);
	int getNumberOfCommands() const;
    CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, bool&);
	CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, int&);
	CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, float&);
	CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, std::string&);
	bool getRemainingCommand() const;
private:
	int parameterCount = 0;
	int parameterProcessed = 0;
	char** parameterString;
};
