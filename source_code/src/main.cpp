// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#ifdef _WIN32
#include <windows.h>
#pragma comment(lib, "winmm.lib")
#endif

#include <thread>
#include "AudioParser.h"
#include "HexParser.h"
#include "CmdLinePara.h"

// Miscellaneous variables
const std::string Version = "1.2.0 beta";
const std::string Platform[] = { "Profi-5E/50E", "MPF-1", "KIM-1", "LC-80"};

// Variables for configuration
int sampleRate = 48000, bitDepth = 8;     // Audio format configuration
int selPlatform = 1, progNumber = 1;      // Program configuration
bool noPlayAudio = false, noQuery = false;
uint8_t chksum = 0;
uint16_t checksumKIM = 0;

/*
struct sPlatform {
    int Number;
    int falseFreqency0;
    int falseFreqency1;
    int pattern0;
    int pattern1;
    int falseCycle1;
    int falseCycle2;
    int trueFreqency1;
    int trueFreqency2;
    int trueCycle1;
    int trueCycle2;
    string Name;
};
*/

void PlayData() {
#ifdef _WIN32
    PlaySoundW(TEXT("data_out.wav"), NULL, SND_SYNC);
#else
    int result = std::system("aplay -q data_out.wav");
    (void)result; // verhindert eine Compiler-Warnung wegen ungenutzter Variable
#endif
}

void printHelp(){
    std::cout << R"(
Use of command line parameter: TapeLoader [OPTIONS]

Some parameters have default values if they are not specified. The default
values are marked in the options list.

Options:
  -i, --inputfile <FILE>  Path to HEX input file
  -t, --target            Select the target microcomputer platform
                            1 = Profi-5E/50E (default)
                            2 = MPF-1
                            3 = KIM-1
                            4 = LC-80
  -n, --number            Program number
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
  TapeLoader -t 3 -n 1 -s 48000 -r 8 -d -i data.hex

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

int main(int argc, char* argv[]) {

    CommandLine CmdLine(argc, argv);                            // Process command line parameter

    if (CmdLine.checkCommand<bool>("-h") == true) {             // Shows help text on terminal
        printHelp();
        return 0;
    }
    
    if (CmdLine.checkCommand<bool>("-v") == true) {             // Shows version text on terminal
        printVersion();
        return 0;
    }
   
    sampleRate = CmdLine.checkCommand<int>("-s");                // Set audio sample rate
    bitDepth = CmdLine.checkCommand<int>("-r");                  // Set audio resolution
    selPlatform = CmdLine.checkCommand<int>("-t");               // Select target platform
    progNumber = CmdLine.checkCommand<int>("-n");                // Set program ID
    noPlayAudio = !CmdLine.checkCommand<bool>("-a");             // Only create *.WAV without playing
    noQuery = (CmdLine.checkCommand<bool>("-d") || noPlayAudio); // Start playing audio without query

    // Start screen and license notice
    std::cout << "TapeLoader Version: " << Version << "\n\n";
    std::cout << "Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)\n";
    std::cout << "Licensed under GPLv3\n";

    // Load hex file
    std::cout << "\nLoad hex-file...\n";
    std::ifstream hexFile;
    hexFileHandler hexFiHa(hexFile);
    hexFiHa.parseFile();

    uint16_t dataLength = hexFiHa.getDataType();
    uint16_t startAddress = hexFiHa.getStartAddress();
    uint16_t endAddress = hexFiHa.getEndAddress();
    uint16_t numberOfBytes = hexFiHa.getAbsDataLen();
    std::cout << "  File format:       " << dataLength << " bit\n";
    std::cout << "  Start address:     " << std::hex << startAddress << " hex\n";
    std::cout << "  End address:       " << std::hex << endAddress << " hex\n";
    std::cout << "  Count of bytes:    " << std::dec << numberOfBytes << "\n\n";

    // Open audio .wav file
    std::cout << "Open audio file...\n";
    std::ofstream audioFile;
    wavFileHandler wavFiHa(audioFile, sampleRate, bitDepth);
    std::cout << "  Samplerate:        " << sampleRate << " Hz\n";
    std::cout << "  Resolution:        " << bitDepth << " bits\n\n";
    
    // Creating audio data from hex file input data
    std::cout << "Processing audio file...\n";
    std::cout << "  Platform:          " << Platform[selPlatform - 1] << "\n";
    std::cout << "  Program number:    " << progNumber << " (0x" << std::hex << progNumber << ")\n\n";

    // Configure .wav Header
    wavFiHa.configFile();
    ProcessAudio ProAud(wavFiHa);

    // Sample audio data
    switch (selPlatform) {
    case 1:                                           // Profi-5E/50E
        ProAud.processCycles(1000, 7000);             // Sync sequence
        ProAud.encodeByte(progNumber & 0xFF);         // Program number (low byte)
        ProAud.encodeByte(progNumber >> 8);           // Program number (high byte)
        ProAud.processCycles(3000, 4);                // Address termination
        ProAud.processCycles(2000, 5400);             // Middle sync
        ProAud.encodeByte(startAddress & 0xFF);       // Memory start address
        ProAud.encodeByte(startAddress >> 8);
        ProAud.encodeByte(endAddress & 0xFF);         // Memory end address
        ProAud.encodeByte(endAddress >> 8);
        for (int i = 0; i < numberOfBytes; i++) {     // Programm data
            ProAud.encodeByte(hexFiHa.getData(i));
        }
        ProAud.processCycles(3000, 4);                // Data termination
        ProAud.processCycles(2000, 2700);             // End sync
        break;
    case 2:                                           // MPF-1
        ProAud.processCycles(1000, 4000);             // Sync sequence
        ProAud.encodeByteMPF(progNumber & 0xFF);      // Program number (low byte)
        ProAud.encodeByteMPF(progNumber >> 8);        // Program number (high byte)
        ProAud.encodeByteMPF((startAddress & 0xFF));  // Memory start address
        ProAud.encodeByteMPF((startAddress >> 8));
        ProAud.encodeByteMPF((endAddress & 0xFF));    // Memory end address
        ProAud.encodeByteMPF((endAddress >> 8));
        chksum = (progNumber & 0xFF) +                // Checksum calculation (CheckSum8 Modulo 256)
                 (progNumber >> 8) +
                 (startAddress & 0xFF) +
                 (startAddress >> 8) +
                 (endAddress & 0xFF) +
                 (endAddress >> 8);
        ProAud.encodeByteMPF(chksum);
        ProAud.processCycles(2000, 4000);             // Middle sync
        for (int i = 0; i < numberOfBytes; i++) {     // Programm data
            ProAud.encodeByteMPF(hexFiHa.getData(i));
        }
        ProAud.processCycles(2000, 4000);             // End sync
        break;
    case 3:                                           // KIM-1
        for (int i = 0; i < 100; i++) {               // Sync sequence
            ProAud.encodeByteKIM1(0x16);
        }
        ProAud.encodeByteKIM1(0x2A);
        ProAud.encodeHexKIM1(progNumber);             // Program number (low byte)
        ProAud.encodeHexKIM1((startAddress & 0xFF));  // Memory start address
        ProAud.encodeHexKIM1((startAddress >> 8));
        ProAud.encodeHexKIM1((endAddress & 0xFF));    // Memory end address
        ProAud.encodeHexKIM1((endAddress >> 8));
        for (int i = 0; i < numberOfBytes; i++) {     // Programm data
            ProAud.encodeHexKIM1(hexFiHa.getData(i));
            checksumKIM += hexFiHa.getData(i);
        }
        ProAud.encodeByteKIM1(0x2F);                  // Data termination
        checksumKIM = checksumKIM +                   // Checksum calculation (CheckSum8 Modulo 256)
                      progNumber +
                      (startAddress & 0xFF) +
                      (startAddress >> 8) +
                      (endAddress & 0xFF) +
                      (endAddress >> 8) - 1;
        ProAud.encodeByteKIM1(checksumKIM & 0x00FF);
        ProAud.encodeByteKIM1(checksumKIM & 0xFF00);
        ProAud.encodeByteKIM1(0x04);                  // End sync
        ProAud.encodeByteKIM1(0x04);
        break;
    case 4:                                           // LC-80
        ProAud.processCycles(1000, 4000);             // Sync sequence
        ProAud.encodeByteLC80(progNumber & 0xFF);     // Program number (low byte)
        ProAud.encodeByteLC80(progNumber >> 8);       // Program number (high byte)
        ProAud.encodeByteLC80((startAddress & 0xFF)); // Memory start address
        ProAud.encodeByteLC80((startAddress >> 8));
        ProAud.encodeByteLC80((endAddress & 0xFF));   // Memory end address
        ProAud.encodeByteLC80((endAddress >> 8));
        chksum = (progNumber & 0xFF) +                // Checksum calculation (CheckSum8 Modulo 256)
                 (progNumber >> 8) +
                 (startAddress & 0xFF) +
                 (startAddress >> 8) +
                 (endAddress & 0xFF) +
                 (endAddress >> 8);
        ProAud.encodeByteLC80(chksum);
        ProAud.processCycles(2000, 4000);             // Middle sync
        for (int i = 0; i < numberOfBytes; i++) {     // Programm data
            ProAud.encodeByteLC80(hexFiHa.getData(i));
        }
        ProAud.processCycles(2000, 4000);             // End sync
        break;
    default:
        std::cout << "\nError: Wrong argument for parameter -p\n";
        exit(1);
    }

    // Close .wav file
    wavFiHa.closeFile();
    int audioDuration = wavFiHa.getDuration();
    std::cout << "  Audio duration:    " << std::dec << audioDuration << " s\n";

    if(!noQuery) std::cout << "\nTo start transfer press enter...";
    while (!noQuery && (getchar() != 10)){}

    if (noPlayAudio == false) {                       // Transfer data
        std::cout << "\nTransfering audio file...\n\n";
        std::thread t1(PlayData);
        wavFiHa.transferData(audioDuration);
        t1.join();
    }

    std::cout << "Done!\n";
    return 0;
}