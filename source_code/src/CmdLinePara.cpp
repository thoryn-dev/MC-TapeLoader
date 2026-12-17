// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "CmdLinePara.h"

// Constructor
CommandLine::CommandLine(int argc, char** argv) : argumentCount(argc), argumentString(argv) {

}

int CommandLine::getNumberOfCommands() const {
	return argumentCount - 1;
}


// Function overloading
CommandLine::CheckCommandStatus  CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, bool& value, const bool defaultValue){
	for (int argumentIndex = 1; argumentIndex < argumentCount; argumentIndex++) {
		for (std::string_view id : identifier)
		{
			if (argumentString[argumentIndex] == id){
				value = !defaultValue;
				return CommandLine::CheckCommandStatus::ValueValid;
			}
		}
	}
	value = defaultValue;
	return CommandLine::CheckCommandStatus::NoArgument;
}

CommandLine::CheckCommandStatus CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, int& value, const int defaultValue){
	for (int argumentIndex = 1; argumentIndex < argumentCount; argumentIndex++) {
		for (std::string_view id : identifier)
		{
			if (argumentString[argumentIndex] == id){
				// Auswertung prüfen
				if (argumentIndex + 1 >= argumentCount) {
					value = defaultValue;
    				return CheckCommandStatus::ValueInvalid;
				}
				try {
					value = std::stoi(argumentString[argumentIndex + 1]);
					return CheckCommandStatus::ValueValid;
				}
				catch (...) {
					value = defaultValue;
					return CheckCommandStatus::ValueInvalid;
				}				
			}
		}
	}
	value = defaultValue;
	return CommandLine::CheckCommandStatus::NoArgument;
}

CommandLine::CheckCommandStatus  CommandLine::checkCommand(std::initializer_list<std::string_view> identifier, std::string& value, std::string_view defaultValue){
	for (int argumentIndex = 1; argumentIndex < argumentCount; argumentIndex++) {
		for (std::string_view id : identifier)
		{
			if (argumentString[argumentIndex] == id){
				if (argumentIndex + 1 >= argumentCount) {
					value = defaultValue;
    				return CheckCommandStatus::ValueInvalid;
				}
				value = argumentString[argumentIndex + 1];
				return CommandLine::CheckCommandStatus::ValueValid;
			}
		}
	}
	value = defaultValue;
	return CommandLine::CheckCommandStatus::NoArgument;
}