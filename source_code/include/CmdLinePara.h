// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <iostream>
#include <string>
#include <cstdint>

class CommandLine {

	int argumentCount, lastCommand = 0;
	char** argumentString;

public:
	CommandLine(int, char**);
	int getNumberOfCommands();

	template <typename T>
    T checkCommand(const std::string&) const = delete;
};

template<>
inline int CommandLine::checkCommand<int>(const std::string& identifier) const {
	for (uint16_t parameterIndex = 1; parameterIndex < argumentCount; parameterIndex++) {
		if (argumentString[parameterIndex] == identifier){
			return std::stoi(argumentString[parameterIndex + 1]);
		}
	}
	return 0;
}

template<>
inline bool CommandLine::checkCommand<bool>(const std::string& identifier) const {
	for (uint16_t parameterIndex = 1; parameterIndex < argumentCount; parameterIndex++) {
		if (argumentString[parameterIndex] == identifier){
			return true;
		}
	}
	return false;
}

template<>
inline std::string CommandLine::checkCommand<std::string>(const std::string& identifier) const {
	for (uint16_t parameterIndex = 1; parameterIndex < argumentCount; parameterIndex++) {
		if (argumentString[parameterIndex] == identifier){
			return argumentString[parameterIndex + 1];
		}
	}
	return "";
}