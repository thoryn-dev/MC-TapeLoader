// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 M. Fiedler (thoryn-dev)

#include "Helper.h"

void printHelp(){
    std::cerr << R"(
Use of command line parameter: TapeLoader [OPTIONS]

Some parameters have default values if they are not specified. The default
values are marked in the options list.

Options:
  -i, --inputfile <FILE>  Path to HEX input file
  -o, --outputfile <FILE> Path to WAV output file
  -t, --target            Select the target microcomputer platform
                            0 = Profi-5E/50E (default)
                            1 = MPF-1
                            2 = KIM-1
                            3 = LC-80
  -p, --programnumber     Program number (default: 1)
  -g, --gain              Volume for soundcard playback with
                          range from 0.0 to -60.0 dBFS
                          (default: -10.0 dBFS)
  -s, --samplerate        Sample rate for WAV output file
                             22050 kHz
                             44100 kHz (default)
                             48000 kHz
                             96000 kHz
                            192000 kHz
  -r, --resolution        Resolution for WAV output file
                             8 bit
                            16 bit (default)
                            24 bit
                            32 bit
  -a, --audioout          Playback encoded data direct on soundcard
  -w, --wavfile           Also stores WAV file despite soundcard output
  -d, --directout         Start audio output without confirmation
  -h, --help              Displays this help and exits the program
  -v, --version           Shows the actual version and exits the program

If no input or output file is specified, the default names data.hex and
data.wav are used. data.hex must be located in the same directory
as TapeLoader.

Example:
  TapeLoader -i inputfile.hex -t 2 -p 1 -g -20.0 -d

)";
}

void printVersion(const std::string_view programVersion){
    std::cerr << "TapeLoader " << programVersion << "\n"
              << "Copyright (C) 2026 M. Fiedler (thoryn-dev)\n"
              << "License GPLv3+: GNU GPL version 3 or later <https://gnu.org/licenses/gpl.html>.\n"
              << "This is free software: you are free to change and redistribute it.\n"
              << "There is NO WARRANTY, to the extent permitted by law.\n"
              << "\n"
              << "Source code: https://github.com/thoryn-dev/MC-TapeLoader\n";
}