// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include <thread>
#include <stdio.h>
#include <string>

#include "HexParser.h"
#include "CmdLinePara.h"
#include "Helper.h"
#include "miniaudio.h"
#include "ConsoleOutput.h"
#include "AudioCodec.h"
#include "Profi5E.h"
#include "MPF1.h"
#include "KIM1.h"
#include "LC80.h"

// Check function of return values of checkCommand
auto checkSyntax = [](CommandLine::CheckCommandStatus status, std::string_view paramName) {
    if (status == CommandLine::CheckCommandStatus::ValueInvalid) {
        msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, std::format("Invalid or missing value for parameter {}!", paramName));
    }
};

// Callback function for miniaudio library
void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    ma_audio_buffer* pBuffer = (ma_audio_buffer*)pDevice->pUserData;
    if (pBuffer == NULL) {
        return;
    }
    
    // Liest die PCM-Frames aus dem Buffer; MA_FALSE verhindert Endlosschleifen (Looping)
    ma_audio_buffer_read_pcm_frames(pBuffer, pOutput, frameCount, MA_FALSE);
    (void)pInput;
}

int main(int argc, char* argv[]) {
    try {
#pragma region Global variable declaration
        // Miscellaneous variables
        constexpr std::string_view programVersion = "1.2.0 limping penguin";
        constexpr std::string_view platformName[] = { "Profi-5E/50E", "MPF-1", "KIM-1", "LC-80"};
        // Variables for configuration initialized with default values
        int audioSampleRate = 48000,              // Audio sample rate (default: 48000 Hz)
            audioResolution = 8,                  // Audio resolution (default: 8 bit)
            targetPlatform = 0,                   // Target platform (default: 0 - Profi-5E)
            programNumber = 1;                    // Program Number (default: 1)
        bool PlayAudio = false,                   // Flag = true - play audio direct on soundcard
             noQuery = false,                     // Flag = true - start playback direct after conversion
             showHelp = false,                    // Flag = true - show help screen and exit
             showVersion = false;                 // Flag = true - show version text and exit
        std::string inputFilePath = "data.hex";   // Store path to input hex file
        std::string outputFilePath = "data.wav";  // Store path to output wav file
        // Buffer to store hex and audio data
        std::vector<uint8_t> dataStream;
        dataStream.reserve(65536);
        std::vector<int32_t> audioStream;
#pragma endregion

#pragma region Parse command line parameter and configure program
        // Class instance to process command line parameters
        CommandLine CmdLine(argc, argv);
        // Get command line parameter and assign config to variables
        checkSyntax(CmdLine.checkCommand({"-h", "--help"}, showHelp),"-h / --help");                         // Shows help text on terminal
        checkSyntax(CmdLine.checkCommand({"-v", "--version"}, showVersion), "-v / --version");               // Shows version text on terminal
        checkSyntax(CmdLine.checkCommand({"-s", "--samplerate"},audioSampleRate), "-s / --samplerate");      // Set audio sample rate
        checkSyntax(CmdLine.checkCommand({"-r", "--resolution"}, audioResolution), "-r / --resolution");     // Set audio resolution
        checkSyntax(CmdLine.checkCommand({"-t", "--target"}, targetPlatform), "-t / --target");              // Select target platform
        checkSyntax(CmdLine.checkCommand({"-p", "--programnumber"}, programNumber), "-p / --programnumber"); // Set program ID
        checkSyntax(CmdLine.checkCommand({"-a", "--audioout"}, PlayAudio), "-a / --audioout");               // Only create WAV without playing
        checkSyntax(CmdLine.checkCommand({"-d", "--directout"}, noQuery), "-d / --directout");               // Start playing audio without query
        checkSyntax(CmdLine.checkCommand({"-i", "--inputfile"}, inputFilePath), "-i / --inputfile");         // Path to input hex file
        checkSyntax(CmdLine.checkCommand({"-o", "--outputfile"}, outputFilePath), "-o / --outputfile");      // Path to output wav file
        // Checking whether all parameters have been processed
        if (CmdLine.getRemainingCommand() == true){
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unknown parameter!");
        }
        // Plausibility check of the values ​​(prevents, for example, out-of-bounds accesses)
        if (targetPlatform < 0 || targetPlatform > 3) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Target platform (-t / --target) must be between 0 and 3!");
        }
        if (audioSampleRate != 44100 && audioSampleRate != 48000 && audioSampleRate != 96000 && audioSampleRate != 192000) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unsupported sample rate parameter (-s / --samplerate)!");
        }
        if (audioResolution != 8 && audioResolution != 16 && audioResolution != 24 && audioResolution != 32) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unsupported resolution parameter (-r / --resolution)!");
        }
        if (programNumber < 0 || programNumber > 65535) { // Todo: Check if all platforms use 16 bit program numbers
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Program number (-p / --programnumber) must be between 0 and 65535!");
        }
#pragma endregion

#pragma region Functions to show help and version screen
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
#pragma endregion

#pragma region Start main part and initialize necessary classes
        // Start screen and license notice
        msgHandler.sendMessage("General", 0, 0, ConsoleOutput::MessageType::isMessage, std::format("TapeLoader Version: {}", programVersion));
        // Initialize class for exeption handling on TapeLoader faults
        FaultHandler faultHandler;
        // Initialize miniaudio library
        ma_result result;
        ma_audio_buffer audioBuffer;
        ma_audio_buffer_config bufferConfig;
        ma_device_config deviceConfig;
        ma_device device;
        // Initialize hex file parser
        HexFileParser hexFileParser(dataStream, inputFilePath);
        // Initialize audio encoder
        AudioCodec audioCodec(audioStream, audioSampleRate, audioResolution);
#pragma endregion

#pragma region Parsing hex file to data buffer and print meta data
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isMessage, "Load hex-file...");
        // Open hex file
        hexFileParser.openHexFile();
        // Parse hex file in data buffer
        hexFileParser.parseFile();
        // Get hex file meta data from parser
        uint16_t dataLength = hexFileParser.getDataType();
        uint16_t startAddress = hexFileParser.getStartAddress();
        uint16_t endAddress = hexFileParser.getEndAddress();
        uint16_t numberOfBytes = hexFileParser.getAbsDataLen();
        // Show hex file meta data on screen
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("File format: {:d} bit", dataLength));
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("Start address: 0x{:X}", startAddress));
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("End address: 0x{:X}", endAddress));
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("Count of bytes: {:d}", numberOfBytes));
#pragma endregion

#pragma region Select target platform and encode hex data into audio stream
        msgHandler.sendMessage("Audio Encoder", 0, 0, ConsoleOutput::MessageType::isMessage, "Process audio encoding...");
        // Select target platform and start audio encoding
        switch (targetPlatform) {
        case 0:{                               
            Profi5E profi5e(audioCodec, dataStream);
            profi5e.SendData(programNumber, startAddress, endAddress, numberOfBytes);
            break;
        }
        case 1:{
            MPF1 mpf1(audioCodec, dataStream);
            mpf1.SendData(programNumber, startAddress, endAddress, numberOfBytes);           
            break;
        }
        case 2:{
            KIM1 kim1(audioCodec, dataStream);
            kim1.SendData(programNumber, startAddress, endAddress, numberOfBytes);
            break;
        }
        case 3:{
            LC80 lc80(audioCodec, dataStream);
            lc80.SendData(programNumber, startAddress, endAddress, numberOfBytes);
            break;
        }
        default:
            break;
        }
        // Calculate playback duration from audio stream buffer
        int audioDuration = audioStream.size() / audioSampleRate;
        // Show audio meta data
        msgHandler.sendMessage("Audio Encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Samplerate: {:d} Hz", audioSampleRate));
        msgHandler.sendMessage("Audio Encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Resolution: {:d} bit", audioResolution));
        // Creating audio data from hex file input data
        msgHandler.sendMessage("Audio Encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Platform: {}", platformName[targetPlatform]));
        msgHandler.sendMessage("Audio Encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Program number: {:d} (0x{:X})", programNumber, programNumber));
        msgHandler.sendMessage("Audio data", 0, 0, ConsoleOutput::MessageType::isInfo, std::format("Audio duration: {:d} s", audioDuration));
#pragma endregion
        


        // Transfer data via soundcard
        if (PlayAudio == true) {
            if(!noQuery)  msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "To start transfer press enter...");
            while (!noQuery && (getchar() != 10)){}


        // Initialize audio interface
        msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Initialize audio interface...");

        constexpr ma_uint32 channels = 1; // Falls Stereo in audioStream liegt, hier auf 2 ändern

        bufferConfig = ma_audio_buffer_config_init(
            ma_format_s32,                  // Passend zu std::vector<int32_t>
            channels,                       // Anzahl der Kanäle
            audioStream.size() / channels,  // Gesamtanzahl der Frames
            audioStream.data(),             // Zeiger auf den Speicher im Vektor
            NULL                            // Keine benutzerdefinierte Speicherfreigabe nötig
        );

        result = ma_audio_buffer_init(&bufferConfig, &audioBuffer);
        if (result != MA_SUCCESS) {
            msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isError, "Could not initialize audio buffer!");
        }

        deviceConfig = ma_device_config_init(ma_device_type_playback);
        deviceConfig.playback.format   = ma_format_s32;
        deviceConfig.playback.channels = channels;
        deviceConfig.sampleRate        = audioSampleRate; // Nutzt deine eingestellte Samplerate
        deviceConfig.dataCallback      = data_callback;
        deviceConfig.pUserData         = &audioBuffer;

        if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
            ma_audio_buffer_uninit(&audioBuffer);
            msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isError, "Failed to open playback device!");
        }

        // Start audio playback on sound device
        msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Transfering audio file to target board...");

        if (ma_device_start(&device) != MA_SUCCESS) {
            ma_device_uninit(&device);
            ma_audio_buffer_uninit(&audioBuffer);
            msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isError, "Failed to start playback device!");
        }

        //msgHandler.progressBar(wavFiHa.getDuration());
        msgHandler.progressBar(audioDuration);

        // Clean up audio interface
        ma_device_uninit(&device);
        ma_audio_buffer_uninit(&audioBuffer);
        msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Audio data transfer successful.");

        }
        msgHandler.sendMessage("General", 0, 0, ConsoleOutput::MessageType::isMessage, "Exit program.");
        return 0;
    }
    catch(const FaultHandler& e)
    {
        return 1;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}