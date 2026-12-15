// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include <thread>
#include "AudioParser.h"
#include "HexParser.h"
#include "CmdLinePara.h"

//#pragma comment(lib, "winmm.lib")

#ifdef _WIN32
#include <windows.h>
#pragma comment(lib, "winmm.lib")
#endif

using namespace std;

// Miscellaneous variables
const string Version = "1.2.0 beta";
const string Platform[] = { "Profi-5E/50E", "MPF-1", "KIM-1", "LC-80"};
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
  -p, --platform          Select the target microcomputer platform
                            1 = Profi-5E/50E (default)
                            2 = MPF-1
                            3 = KIM-1
                            4 = LC-80
  -n, --number            Program number
  -s, --samplerate        Sample rate for WAV output file
                            1 =  44.1 kHz
                            2 =  48.0 kHz (default)
                            3 =  96.0 kHz
                            4 = 192.0 kHz
  -r, --resolution        Resolution for WAV output file
                            1 =  8 bit (default)
                            2 = 16 bit
                            3 = 24 bit
                            4 = 32 bit
  -a, --audioout          Playback WAV file direct on soundcard
                          audio output
  -d, --directout         Start audio output without confirmation
  -h, --help              Displays this help and exits the program

Example:
  TapeLoader -p 3 -d -i data.hex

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

    // Process command line parameter
    CommandLine CmdLine(argc, argv);
    // Shows help text on terminal
    if (CmdLine.checkCommand("h") == true) {
        printHelp();
        return 0;
    }
    // Shows version text on terminal
    if (CmdLine.checkCommand("v") == true) {
        printVersion();
        return 0;
    }

    // Start screen and license notice
    cout << "TapeLoader Version: " << Version << "\n\n";
    cout << "Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)\n";
    cout << "Licensed under GPLv3\n";

    // Set audio sample rate
    if (CmdLine.checkCommand("s") == true) {
        switch (CmdLine.getParameterValue()) {
        case 1:
            sampleRate = 44100; break;
        case 2:
            sampleRate = 48000; break;
        case 3:
            sampleRate = 96000; break;
        case 4:
            sampleRate = 192000; break;
        default:
            cout << "\nError:, Wrong argument for parameter /s!\n";
            exit(1);
        }
    }
    // Set audio resolution
    if (CmdLine.checkCommand("r") == true) {
        switch (CmdLine.getParameterValue()) {
        case 1:
            bitDepth = 8; break;
        case 2:
            bitDepth = 16; break;
        case 3:
            bitDepth = 24; break;
        case 4:
            bitDepth = 32; break;
        default:
            cout << "\nError: Wrong argument for parameter /r!\n";
            exit(1);
        }
    }
    // Select target platform
    if (CmdLine.checkCommand("p") == true) {
        selPlatform = CmdLine.getParameterValue();
    }
    // Set program ID
    if (CmdLine.checkCommand("n") == true) {
        progNumber = CmdLine.getParameterValue();
    }
    // Only create .wav without playing
    noPlayAudio = !CmdLine.checkCommand("a");
    // start playing audio without query
    noQuery = (CmdLine.checkCommand("d") || noPlayAudio);

    // Load hex file
    cout << "\nLoad hex-file...\n";
    ifstream hexFile;
    hexFileHandler hexFiHa(hexFile);
    hexFiHa.parseFile();

    uint16_t dataLength = hexFiHa.getDataType();
    uint16_t startAddress = hexFiHa.getStartAddress();
    uint16_t endAddress = hexFiHa.getEndAddress();
    uint16_t numberOfBytes = hexFiHa.getAbsDataLen();
    cout << "  File format:       " << dataLength << " bit\n";
    cout << "  Start address:     " << hex << startAddress << " hex\n";
    cout << "  End address:       " << hex << endAddress << " hex\n";
    cout << "  Count of bytes:    " << dec << numberOfBytes << "\n\n";

    // Open audio .wav file
    cout << "Open audio file...\n";
    ofstream audioFile;
    wavFileHandler wavFiHa(audioFile, sampleRate, bitDepth);
    cout << "  Samplerate:        " << sampleRate << " Hz\n";
    cout << "  Resolution:        " << bitDepth << " bits\n\n";
    
    // Creating audio data from hex file input data
    cout << "Processing audio file...\n";
    cout << "  Platform:          " << Platform[selPlatform - 1] << "\n";
    cout << "  Program number:    " << progNumber << " (0x" << hex << progNumber << ")\n\n";

    // Configure .wav Header
    wavFiHa.configFile();
    ProcessAudio ProAud(wavFiHa);

    // Sample audio data
    switch (selPlatform) {
    case 1: // Profi-5E/50E
        // Sync sequence
        ProAud.processCycles(1000, 7000);
        // Program number
        ProAud.encodeByte(progNumber & 0xFF); // Low Byte
        ProAud.encodeByte(progNumber >> 8);   // High byte
        // Address termination
        ProAud.processCycles(3000, 4);
        // Middle sync
        ProAud.processCycles(2000, 5400);
        // Memory start address
        ProAud.encodeByte(startAddress & 0xFF);
        ProAud.encodeByte(startAddress >> 8);
        // Memory end address
        ProAud.encodeByte(endAddress & 0xFF);
        ProAud.encodeByte(endAddress >> 8);
        // Programm data
        for (int i = 0; i < numberOfBytes; i++) {
            ProAud.encodeByte(hexFiHa.getData(i));
        }
        // Data termination
        ProAud.processCycles(3000, 4);
        // End sync
        ProAud.processCycles(2000, 2700);
        break;
    case 2: // MPF-1
        // Sync sequence
        ProAud.processCycles(1000, 4000);
        // Program number
        ProAud.encodeByteMPF(progNumber & 0xFF); // Low Byte
        ProAud.encodeByteMPF(progNumber >> 8);   // High Byte
        // Memory start address
        ProAud.encodeByteMPF((startAddress & 0xFF));
        ProAud.encodeByteMPF((startAddress >> 8));
        // Memory end address
        ProAud.encodeByteMPF((endAddress & 0xFF));
        ProAud.encodeByteMPF((endAddress >> 8));
        // Checksum calculation
        // CheckSum8 Modulo 256
        chksum = (progNumber & 0xFF) + (progNumber >> 8) + (startAddress & 0xFF) + (startAddress >> 8) + (endAddress & 0xFF) + (endAddress >> 8);
        ProAud.encodeByteMPF(chksum);
        // Middle sync
        ProAud.processCycles(2000, 4000);
        // Programm data
        for (int i = 0; i < numberOfBytes; i++) {
            ProAud.encodeByteMPF(hexFiHa.getData(i));
        }
        // End sync
        ProAud.processCycles(2000, 4000);
        break;
    case 3: // KIM-1
        // Sync sequence
        for (int i = 0; i < 100; i++) {
            ProAud.encodeByteKIM1(0x16);
        }
        ProAud.encodeByteKIM1(0x2A);
        // Program number
        ProAud.encodeHexKIM1(progNumber); // Low Byte
        // Memory start address
        ProAud.encodeHexKIM1((startAddress & 0xFF));
        ProAud.encodeHexKIM1((startAddress >> 8));
        // Memory end address
        ProAud.encodeHexKIM1((endAddress & 0xFF));
        ProAud.encodeHexKIM1((endAddress >> 8));
        // Programm data
        for (int i = 0; i < numberOfBytes; i++) {
            ProAud.encodeHexKIM1(hexFiHa.getData(i));
            checksumKIM += hexFiHa.getData(i);
        }
        // Data termination
        ProAud.encodeByteKIM1(0x2F);
        // Checksum calculation
        // CheckSum8 Modulo 256
        checksumKIM = checksumKIM + progNumber + (startAddress & 0xFF) + (startAddress >> 8) + (endAddress & 0xFF) + (endAddress >> 8) - 1;
        ProAud.encodeByteKIM1(checksumKIM & 0x00FF);
        ProAud.encodeByteKIM1(checksumKIM & 0xFF00);
        // End sync
        ProAud.encodeByteKIM1(0x04);
        ProAud.encodeByteKIM1(0x04);
        break;
    case 4: // LC-80
        // Sync sequence
        ProAud.processCycles(1000, 4000);
        // Program number
        ProAud.encodeByteLC80(progNumber & 0xFF); // Low Byte
        ProAud.encodeByteLC80(progNumber >> 8);   // High byte
        // Memory start address
        ProAud.encodeByteLC80((startAddress & 0xFF));
        ProAud.encodeByteLC80((startAddress >> 8));
        // Memory end address
        ProAud.encodeByteLC80((endAddress & 0xFF));
        ProAud.encodeByteLC80((endAddress >> 8));
        // Checksum calculation
        // CheckSum8 Modulo 256
        chksum = (progNumber & 0xFF) + (progNumber >> 8) + (startAddress & 0xFF) + (startAddress >> 8) + (endAddress & 0xFF) + (endAddress >> 8);
        ProAud.encodeByteLC80(chksum);
        // Middle sync
        ProAud.processCycles(2000, 4000);
        // Programm data
        for (int i = 0; i < numberOfBytes; i++) {
            ProAud.encodeByteLC80(hexFiHa.getData(i));
        }
        // End sync
        ProAud.processCycles(2000, 4000);
        break;
    default:
        cout << "\nError: Wrong argument for parameter /p!\n";
        exit(1);
    }

    // Close .wav file
    wavFiHa.closeFile();
    int audioDuration = wavFiHa.getDuration();
    cout << "  Audio duration:    " << dec << audioDuration << " s\n";

    if(!noQuery) cout << "\nTo start transfer press enter...";
    while (!noQuery && (getchar() != 10))
    {
    }

    if (noPlayAudio == false) {
        // Transfer data
        cout << "\nTransfering audio file...\n\n";
        thread t1(PlayData);
        wavFiHa.transferData(audioDuration);
        t1.join();
    }

    cout << "Done!\n";
    return 0;
}