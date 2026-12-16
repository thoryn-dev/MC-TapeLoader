// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include "CmdLinePara.h"

// Constructor
CommandLine::CommandLine(int argc, char** argv) : argumentCount(argc), argumentString(argv) {

}

int CommandLine::getNumberOfCommands() {
	return argumentCount - 1;
}
