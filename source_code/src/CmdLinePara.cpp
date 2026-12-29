// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "CmdLinePara.h"

// Constructor
CommandLine::CommandLine(int argc, char** argv) : parameterCount(argc), parameterString(argv) {
	parameterProcessed = parameterCount - 1;
}

int CommandLine::getNumberOfCommands() const {
	return parameterCount - 1;
}


// Function overloading for bool values
CommandLine::CheckCommandStatus  CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, bool& value){
	for (int parameterIndex = 1; parameterIndex < parameterCount; parameterIndex++) {
		for (std::string_view id : identifier)
		{
			if (parameterString[parameterIndex] == id){
				value = !value;
				parameterProcessed--;
				return CommandLine::CheckCommandStatus::ValueValid;
			}
		}
	}
	return CommandLine::CheckCommandStatus::NoParameter;
}

// Function overloading for int values
CommandLine::CheckCommandStatus CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, int& value){
	for (int parameterIndex = 1; parameterIndex < parameterCount; parameterIndex++) {
		for (std::string_view id : identifier)
		{
			if (parameterString[parameterIndex] == id){
				// Auswertung prüfen
				if (parameterIndex + 1 >= parameterCount) {
    				return CheckCommandStatus::ValueInvalid;
				}
				try {
					value = std::stoi(parameterString[parameterIndex + 1]);
					parameterProcessed = parameterProcessed - 2;
					return CheckCommandStatus::ValueValid;
				}
				catch (...) {
					return CheckCommandStatus::ValueInvalid;
				}				
			}
		}
	}
	return CommandLine::CheckCommandStatus::NoParameter;
}

// Function overloading for float values
CommandLine::CheckCommandStatus CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, float& value){
	for (int parameterIndex = 1; parameterIndex < parameterCount; parameterIndex++) {
		for (std::string_view id : identifier)
		{
			if (parameterString[parameterIndex] == id){
				// Auswertung prüfen
				if (parameterIndex + 1 >= parameterCount) {
    				return CheckCommandStatus::ValueInvalid;
				}
				try {
					value = std::stof(parameterString[parameterIndex + 1]);
					parameterProcessed = parameterProcessed - 2;
					return CheckCommandStatus::ValueValid;
				}
				catch (...) {
					return CheckCommandStatus::ValueInvalid;
				}				
			}
		}
	}
	return CommandLine::CheckCommandStatus::NoParameter;
}

// Function overloading for string values
CommandLine::CheckCommandStatus  CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, std::string& value){
	for (int parameterIndex = 1; parameterIndex < parameterCount; parameterIndex++) {
		for (std::string_view id : identifier)
		{
			if (parameterString[parameterIndex] == id){
				if (parameterIndex + 1 >= parameterCount) {
    				return CheckCommandStatus::ValueInvalid;
				}
				value = parameterString[parameterIndex + 1];
				parameterProcessed = parameterProcessed - 2;
				return CommandLine::CheckCommandStatus::ValueValid;
			}
		}
	}
	return CommandLine::CheckCommandStatus::NoParameter;
}

bool CommandLine::getRemainingCommand() const {
	if (parameterProcessed == 0) {
		return false;
	}
	return true;	
}