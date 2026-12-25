// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#include <thread>
#include <stdio.h>
#include <string>

#include "AudioParser.h"
#include "HexParser.h"
#include "CmdLinePara.h"
#include "Helper.h"
#include "miniaudio.h"
#include "ConsoleOutput.h"
#include "AudioCodec.h"
#include "Profi5E.h"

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
    try
    {
        // Miscellaneous variables
        constexpr std::string_view programVersion = "1.2.0 limping penguin";
        constexpr std::string_view platformName[] = { "Profi-5E/50E", "MPF-1", "KIM-1", "LC-80"};

        // Variables for configuration initialized with default values
        int sampleRate = 48000,    // Audio format configuration
            bitDepth = 8,    
            targetPlatform = 0,    // Program configuration
            progNumber = 1;      
        bool PlayAudio = false,
             noQuery = false,
             showHelp = false,
             showVersion = false;
        std::vector<uint8_t> dataStream;
        std::vector<int32_t> audioStream;

        uint8_t chksum = 0;
        uint16_t checksumKIM = 0;

        std::string inputFilePath = "data.hex";
        std::string outputFilePath = "data.wav";

        //ConsoleOutput msgHandler;       // Class instance to process command line messages
        TapeLoaderFault tapFault;        // Class for exeption handling on TapeLoader faults
        
        ma_result result;                // Variable declaration for miniaudio interface and decode
        ma_audio_buffer audioBuffer;
        ma_audio_buffer_config bufferConfig;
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
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unknown parameter!");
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
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Target platform (-t / --target) must be between 0 and 3!");
        }
        if (sampleRate != 44100 && sampleRate != 48000 && sampleRate != 96000 && sampleRate != 192000) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unsupported sample rate parameter (-s / --samplerate)!");
        }
        if (bitDepth != 8 && bitDepth != 16 && bitDepth != 24 && bitDepth != 32) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unsupported resolution parameter (-r / --resolution)!");
        }
        if (progNumber < 0 || progNumber > 65535) { // Check if all platforms use 16 bit program numbers
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Program number (-p / --programnumber) must be between 0 and 65535!");
        }

        // Start screen and license notice
        msgHandler.sendMessage("General", 0, 0, ConsoleOutput::MessageType::isMessage, std::format("TapeLoader Version: {}", programVersion));

        // Load hex file
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isMessage, "Load hex-file...");
        std::ifstream hexFile;
        hexFileHandler hexFiHa(hexFile, inputFilePath);
        hexFiHa.parseFile();

        uint16_t dataLength = hexFiHa.getDataType();
        uint16_t startAddress = hexFiHa.getStartAddress();
        uint16_t endAddress = hexFiHa.getEndAddress();
        uint16_t numberOfBytes = hexFiHa.getAbsDataLen();
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("File format: {:d} bit", dataLength));
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("Start address: 0x{:X}", startAddress));
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("End address: 0x{:X}", endAddress));
        msgHandler.sendMessage(inputFilePath, 0, 0, ConsoleOutput::MessageType::isData, std::format("Count of bytes: {:d}", numberOfBytes));
        // std::hex std::dec
        // Open audio .wav file
        msgHandler.sendMessage(outputFilePath, 0, 0, ConsoleOutput::MessageType::isMessage, "Open audio file...");
        std::ofstream audioFile;
        wavFileHandler wavFiHa(audioFile, outputFilePath, sampleRate, bitDepth);
        msgHandler.sendMessage("Audio data", 0, 0, ConsoleOutput::MessageType::isData, std::format("Samplerate: {:d} Hz", sampleRate));
        msgHandler.sendMessage("Audio data", 0, 0, ConsoleOutput::MessageType::isData, std::format("Resolution: {:d} bit", bitDepth));

        // Creating audio data from hex file input data
        msgHandler.sendMessage(outputFilePath, 0, 0, ConsoleOutput::MessageType::isMessage, "Processing audio file...");
        msgHandler.sendMessage("Audio data", 0, 0, ConsoleOutput::MessageType::isData, std::format("Platform: {}", platformName[targetPlatform]));
        msgHandler.sendMessage("Audio data", 0, 0, ConsoleOutput::MessageType::isData, std::format("Program number: {:d} (0x{:X})", progNumber, progNumber));

        // Configure .wav Header
        wavFiHa.configFile();
        ProcessAudio ProAud(wavFiHa);
        AudioCodec audioCodec(audioStream, sampleRate, bitDepth);
        Profi5E profi5e(audioCodec, hexFiHa);
        // Sample audio data
        switch (targetPlatform) {
        case 0:                                           
            // Profi-5E/50E
            profi5e.SendData(progNumber, startAddress, endAddress, numberOfBytes);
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
            break;
        }

        // Close WAV file
        wavFiHa.closeFile();
        int audioDuration = wavFiHa.getDuration();
        msgHandler.sendMessage("Audio data", 0, 0, ConsoleOutput::MessageType::isInfo, std::format("Audio duration: {:d} s", audioDuration));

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
        deviceConfig.sampleRate        = sampleRate; // Nutzt deine eingestellte Samplerate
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
        msgHandler.progressBar(13);

        // Clean up audio interface
        ma_device_uninit(&device);
        ma_audio_buffer_uninit(&audioBuffer);
        msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Audio data transfer successful.");

        }
        msgHandler.sendMessage("General", 0, 0, ConsoleOutput::MessageType::isMessage, "Exit program.");
        return 0;
    }
    catch(const TapeLoaderFault& e)
    {
        return 1;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}