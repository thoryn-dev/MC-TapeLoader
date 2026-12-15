// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "CmdLinePara.h"

//using namespace std;

// Constructor
CommandLine::CommandLine(int argc, char** argv) : argumentCount(argc), argumentString(argv) {

}

int CommandLine::getNumberOfCommands() {
	return argumentCount - 1;
}

bool CommandLine::checkCommand(const char* identifier)
{
	for (int i = 0; i < argumentCount; i++) {
		if (argumentString[i][0] == '-') {
			argumentString[i][1] = tolower(argumentString[i][1]);
			if (argumentString[i][1] == *identifier) {
				lastCommand = i;
				//cout << "Index: " << lastCommand << "\n";
				return true;
			}
		}
	}
	return false;
}

int CommandLine::getParameterValue() {
	lastCommand += 1;
	return std::stoi(argumentString[lastCommand]);
}

char* CommandLine::getParameterString() {
	lastCommand += 1;
	return (argumentString[lastCommand]);
}
