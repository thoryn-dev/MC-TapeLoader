// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <iostream>
#include <string>
#include <vector>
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

/*
Funktionen mit Templates für verschiedene Kommandozeilenwerte wie int, float, text usw. Man gibt den Parameter an z.B. -s bzw. -samplerate und erhält dem wert als integer z.B. 48000 zurück. Verschiedene Parameter die gleichzeitig ausgewertet werden sollen übergibt man über optionale Parameter an die Funktion, lediglich der erste Parameter muss übergebene werde, weil die AUswertung sonst keinen Sinn machen würde. So kann man werte wie die oben Beschriebene 48000 direkt in eine Variable schreiben, die später im Programm verwendet wird.
*/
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