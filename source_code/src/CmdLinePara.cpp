// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include <iostream>
#include <string>
#include "CmdLinePara.h"

using namespace std;

CommandLine::CommandLine(int argc, char** argv) : argc(argc), argv(argv) {
}

int CommandLine::getNumbOfCmd() {
	return argc - 1;
}

bool CommandLine::checkCommand(const char* identifier)
{
	for (int i = 0; i < argc; i++) {
		if (argv[i][0] == '/') {
			argv[i][1] = tolower(argv[i][1]);
			if (argv[i][1] == *identifier) {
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
	return stoi(argv[lastCommand]);
}

char* CommandLine::getParameterString() {
	lastCommand += 1;
	return (argv[lastCommand]);
}
