// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <iostream>
#include <string>

class CommandLine {

	int argumentCount, lastCommand = 0;
	char** argumentString;

public:
	CommandLine(int, char**);
	int getNumberOfCommands();
	bool checkCommand(const char*);
	int getParameterValue();
	char* getParameterString();

};