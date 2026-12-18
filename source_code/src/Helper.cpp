#include "Helper.h"

void printHelp(){
    std::cout << R"(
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
  -p, --programnumber     Program number
  -s, --samplerate        Sample rate for WAV output file
                             44100 kHz
                             48000 kHz (default)
                             96000 kHz
                            192000 kHz
  -r, --resolution        Resolution for WAV output file
                             8 bit (default)
                            16 bit
                            24 bit
                            32 bit
  -a, --audioout          Playback WAV file direct on soundcard
                          audio output
  -d, --directout         Start audio output without confirmation
  -h, --help              Displays this help and exits the program
  -v, --version           Shows the actual version and exits the program

Example:
  TapeLoader -t 2 -n 1 -s 48000 -r 8 -d

)";
}

void printVersion(){
    std::cout << R"(
TapeLoader 1.2.0 beta
Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)
License GPLv3+: GNU GPL version 3 or later <https://gnu.org/licenses/gpl.html>.
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.

Source code: https://github.com/thoryn-dev/MC-TapeLoader

)";
}

void PlayData(const std::string path) {
    #ifdef _WIN32
        PlaySoundW(TEXT(path), NULL, SND_SYNC);
    #else
        std::string playCommand = "aplay -q " + path;
        int result = std::system(playCommand.c_str());
        (void)result; // verhindert eine Compiler-Warnung wegen ungenutzter Variable
    #endif
}