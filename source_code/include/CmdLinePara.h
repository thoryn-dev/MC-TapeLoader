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
	    NoArgument			 = 2
    };
	CommandLine(int, char**);
	int getNumberOfCommands() const;
    CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, bool&, bool = false);
	CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, int&, int = 0);
	CheckCommandStatus checkCommand(std::initializer_list<std::string_view>, std::string&, std::string_view = "");
private:
	int argumentCount = 0;
	char** argumentString;
};
