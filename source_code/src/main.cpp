// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#define MINIAUDIO_IMPLEMENTATION

#include <thread>
#include <stdio.h>

#include "AudioParser.h"
#include "HexParser.h"
#include "CmdLinePara.h"
#include "Helper.h"
#include "miniaudio.h"

// Miscellaneous variables
const std::string Version = "1.2.0 beta";
const std::string Platform[] = { "Profi-5E/50E", "MPF-1", "KIM-1", "LC-80"};

// Variables for configuration initialized with default values
int sampleRate = 48000,    // Audio format configuration
    bitDepth = 8,    
    targetPlatform = 0,    // Program configuration
    progNumber = 1;      
bool PlayAudio = false,
     noQuery = false,
     showHelp = false,
     showVersion = false;

uint8_t chksum = 0;
uint16_t checksumKIM = 0;

std::string inputFilePath = "data.hex";
std::string outputFilePath = "data.wav";

// Check function of return values of checkCommand
auto checkSyntax = [](CommandLine::CheckCommandStatus status, std::string_view paramName) {
    if (status == CommandLine::CheckCommandStatus::ValueInvalid) {
        std::cerr << "Error: Invalid or missing value for parameter " << paramName << "!\n";
        exit(1);
    }
};

// Callback function for miniaudio library
void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
    if (pDecoder == NULL) {
        return;
    }
    
    ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, NULL);
    (void)pInput;
}

int main(int argc, char* argv[]) {

    // Variable declaration for miniaudio interface and decode
    ma_result result;
    ma_decoder decoder;
    ma_device_config deviceConfig;
    ma_device device;

    CommandLine CmdLine(argc, argv); // Class instance to process command line parameters
    
    checkSyntax(CmdLine.checkCommand({"-h", "--help"}, showHelp),"-h / --help");                      // Shows help text on terminal
    checkSyntax(CmdLine.checkCommand({"-v", "--version"}, showVersion), "-v / --version");            // Shows version text on terminal
    checkSyntax(CmdLine.checkCommand({"-s", "--samplerate"},sampleRate), "-s / --samplerate");        // Set audio sample rate
    checkSyntax(CmdLine.checkCommand({"-r", "--resolution"}, bitDepth), "-r / --resolution");         // Set audio resolution
    checkSyntax(CmdLine.checkCommand({"-t", "--target"}, targetPlatform), "-t / --target");           // Select target platform
    checkSyntax(CmdLine.checkCommand({"-p", "--programnumber"}, progNumber), "-p / --programnumber"); // Set program ID
    checkSyntax(CmdLine.checkCommand({"-a", "--audioout"}, PlayAudio), "-a / --audioout");            // Only create WAV without playing
    checkSyntax(CmdLine.checkCommand({"-d", "--directout"}, noQuery), "-d / --directout");            // Start playing audio without query
    checkSyntax(CmdLine.checkCommand({"-i", "--inputfile"}, inputFilePath), "-i / --inputfile");      // Path to input hex file
    checkSyntax(CmdLine.checkCommand({"-o", "--outputfile"}, outputFilePath), "-o / --outputfile");   // Path to output wav file

    // Checking whether all parameters have been processed
    if (CmdLine.getRemainingCommand() == true){
        std::cerr << "Unknown parameter!\n";
        return 1;
    }
    // Call function to shows help text on terminal
    if (showHelp) {
        printHelp();
        return 0;
    }
    // Call function to shows version text on terminal
    if (showVersion) {
        printVersion();
        return 0;
    }

    // Plausibility check of the values ​​(prevents, for example, out-of-bounds accesses)
    if (targetPlatform < 0 || targetPlatform > 3) {
        std::cerr << "Error: Target platform (-t) must be between 0 and 3!\n";
        return 1;
    }
    if (sampleRate != 44100 && sampleRate != 48000 && sampleRate != 96000 && sampleRate != 192000) {
        std::cerr << "Error: Unsupported sample rate (-s)!\n";
        return 1;
    }
    if (bitDepth != 8 && bitDepth != 16 && bitDepth != 24 && bitDepth != 32) {
        std::cerr << "Error: Unsupported resolution (-r)!\n";
        return 1;
    }
    if (progNumber < 0 || progNumber > 65535) { // Check if all platforms use 16 bit program numbers
        std::cerr << "Error: Program number (-p) must be between 0 and 65535!\n";
        return 1;
    }
    
    // Start screen and license notice
    std::cout << "TapeLoader Version: " << Version << "\n";
    std::cout << "Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)\n";
    std::cout << "Licensed under GPLv3\n";

    // Load hex file
    std::cout << "\nLoad hex-file...\n";
    std::ifstream hexFile;
    hexFileHandler hexFiHa(hexFile, inputFilePath);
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
    wavFileHandler wavFiHa(audioFile, outputFilePath, sampleRate, bitDepth);
    std::cout << "  Samplerate:        " << sampleRate << " Hz\n";
    std::cout << "  Resolution:        " << bitDepth << " bits\n\n";
    
    // Creating audio data from hex file input data
    std::cout << "Processing audio file...\n";
    std::cout << "  Platform:          " << Platform[targetPlatform] << "\n";
    std::cout << "  Program number:    " << progNumber << " (0x" << std::hex << progNumber << ")\n\n";

    // Configure .wav Header
    wavFiHa.configFile();
    ProcessAudio ProAud(wavFiHa);

    // Sample audio data
    switch (targetPlatform) {
    case 0:                                           // Profi-5E/50E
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
    case 1:                                           // MPF-1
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
    case 2:                                           // KIM-1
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
    case 3:                                           // LC-80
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
        std::cout << "\nError: Wrong value for parameter -t\n";
        return 1;
    }

    // Close WAV file
    wavFiHa.closeFile();
    int audioDuration = wavFiHa.getDuration();
    std::cout << "  Audio duration:    " << std::dec << audioDuration << " s\n";

    // Transfer data via soundcard
    if (PlayAudio == true) {
        if(!noQuery) std::cout << "\nTo start transfer press enter...";
        while (!noQuery && (getchar() != 10)){}

        // Initialize audio interface
        std::cout << "Initialize audio interface...\n";

        result = ma_decoder_init_file(outputFilePath.c_str(), NULL, &decoder);
        if (result != MA_SUCCESS) {
            std::cerr << "Could not load output file!\n";
            return 1;
        }

        deviceConfig = ma_device_config_init(ma_device_type_playback);
        deviceConfig.playback.format   = decoder.outputFormat;
        deviceConfig.playback.channels = decoder.outputChannels;
        deviceConfig.sampleRate        = decoder.outputSampleRate;
        deviceConfig.dataCallback      = data_callback;
        deviceConfig.pUserData         = &decoder;

        if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
            std::cerr << "Failed to open playback device!\n";
            ma_decoder_uninit(&decoder);
            return 1;
        }

        // Start audio playback on sound device
        std::cout << "\nTransfering audio file to target board...\n\n";

        if (ma_device_start(&device) != MA_SUCCESS) {
            std::cerr << "Failed to start playback device!\n";
            ma_device_uninit(&device);
            ma_decoder_uninit(&decoder);
            return 1;
        }

        wavFiHa.transferData(audioDuration);
        // Clean up audio interface
        ma_device_uninit(&device);
        ma_decoder_uninit(&decoder);
        std::cout << "Audio data transfer successful.\n";
        return 0;
    }

    std::cout << "Done!\n";
    return 0;
}