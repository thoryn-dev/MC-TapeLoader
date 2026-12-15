// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once

class CommandLine {
	int argc, lastCommand = 0;
	char** argv;
public:
	CommandLine(int, char**);
	int getNumbOfCmd();
	bool checkCommand(const char*);
	int getParameterValue();
	char* getParameterString();
};