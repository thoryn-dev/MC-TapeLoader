// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 M. Fiedler (thoryn-dev)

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

#pragma region Lambdas and Callbacks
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
#pragma endregion

int main(int argc, char* argv[]) {
    try {
#pragma region Global variable declaration
        // Miscellaneous variables
        constexpr std::string_view programVersion = "1.3.0 (limping penguin)";
        constexpr std::string_view platformName[] = { "Profi-5E/50E", "MPF-1", "KIM-1", "LC-80"};
        // Variables for configuration initialized with default values
        bool PlayAudio = false,                   // Flag = true - play audio direct on soundcard
             noQuery = false,                     // Flag = true - start playback direct after conversion
             showHelp = false,                    // Flag = true - show help screen and exit
             showVersion = false,                 // Flag = true - show version text and exit
             additionalFile = false;              // Flag = true - additional wav file despite direct audio output
        int audioSampleRate = 44100,              // Audio sample rate (default: 48000 Hz)
            audioResolution = 16,                 // Audio resolution (default: 16 bit)
            targetPlatform = 0,                   // Target platform (default: 0 - Profi-5E)
            programNumber = 1;                    // Program Number (default: 1)
        float outputVolume = -10.0f;              // Output Volume of playback on soundcard (default: -10 dBFS)
        std::string inputFilePath = "data.hex";   // Store path to input hex file
        std::string outputFilePath = "data.wav";  // Store path to output wav file
        // Buffer to store hex and audio data
        std::vector<uint8_t> dataStream;
        dataStream.reserve(65536);
        std::vector<float> audioStream;
        audioStream.reserve(12500000);
#pragma endregion

#pragma region Parse command line parameter and configure program
        // Class instance to process command line parameters
        CommandLine CmdLine(argc, argv);
        // Get command line parameter and assign config to variables
        checkSyntax(CmdLine.checkCommand({"-i", "--inputfile"}, inputFilePath), "-i / --inputfile");         // Path to input hex file
        checkSyntax(CmdLine.checkCommand({"-o", "--outputfile"}, outputFilePath), "-o / --outputfile");      // Path to output wav file
        checkSyntax(CmdLine.checkCommand({"-t", "--target"}, targetPlatform), "-t / --target");              // Select target platform
        checkSyntax(CmdLine.checkCommand({"-p", "--programnumber"}, programNumber), "-p / --programnumber"); // Set program ID
        checkSyntax(CmdLine.checkCommand({"-g", "--gain"}, outputVolume), "-g / --gain");                    // Volume (gain) for soundcard playback
        checkSyntax(CmdLine.checkCommand({"-s", "--samplerate"},audioSampleRate), "-s / --samplerate");      // Set audio sample rate
        checkSyntax(CmdLine.checkCommand({"-r", "--resolution"}, audioResolution), "-r / --resolution");     // Set audio resolution
        checkSyntax(CmdLine.checkCommand({"-a", "--audioout"}, PlayAudio), "-a / --audioout");               // Only create WAV without playing
        checkSyntax(CmdLine.checkCommand({"-w", "--wavfile"}, additionalFile), "-w / --wavfile");            // Create wav file additional to direct output
        checkSyntax(CmdLine.checkCommand({"-d", "--directout"}, noQuery), "-d / --directout");               // Start playing audio without query
        checkSyntax(CmdLine.checkCommand({"-h", "--help"}, showHelp),"-h / --help");                         // Shows help text on terminal
        checkSyntax(CmdLine.checkCommand({"-v", "--version"}, showVersion), "-v / --version");               // Shows version text on terminal
        // Checking whether all parameters have been processed
        if (CmdLine.getRemainingCommand() == true){
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unknown parameter!");
        }
        // Plausibility check of the values ​​(prevents, for example, out-of-bounds accesses)
        if (targetPlatform < 0 || targetPlatform > 3) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Target platform (-t / --target) must be between 0 and 3!");
        }
        if (programNumber < 0 || programNumber > 65535) { // Todo: Check if all platforms use 16 bit program numbers
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Program number (-p / --programnumber) must be between 0 and 65535!");
        }
        if (outputVolume < -60.0f || outputVolume > 0.0f) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Volume (-g / --gain) must be between 0.0 and -60.0!");
        }
        if (audioSampleRate != 22050 && audioSampleRate != 44100 && audioSampleRate != 48000 && audioSampleRate != 96000 && audioSampleRate != 192000) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unsupported sample rate parameter (-s / --samplerate)!");
        }
        if (audioResolution != 8 && audioResolution != 16 && audioResolution != 24 && audioResolution != 32) {
            msgHandler.sendMessage("Parameter", 0, 0, ConsoleOutput::MessageType::isError, "Unsupported resolution parameter (-r / --resolution)!");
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
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isMessage, "Process audio encoding...");
        // Set maximum level in audio stream to 90% to prevent overshot and clipping
        audioCodec.setMaximumAmplitude(0.9);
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
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Samplerate: {:d} Hz", audioSampleRate));
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Resolution: {:d} bit", audioResolution));
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Volume: {:.1f} dBFS", outputVolume));
        // Creating audio data from hex file input data
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Platform: {}", platformName[targetPlatform]));
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isData, std::format("Program number: {:d} (0x{:X})", programNumber, programNumber));
        msgHandler.sendMessage("Audio encoder", 0, 0, ConsoleOutput::MessageType::isInfo, std::format("Audio duration: {:d} s", audioDuration));
#pragma endregion

#pragma region Playback audio stream on soundcard
        // Transfer data via soundcard
        if (PlayAudio == true) {
            if(!noQuery)  msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "To start transfer press enter...");
            while (!noQuery && (getchar() != 10)){}
            // Initialize audio interface
            msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Initialize audio interface...");
            // Config audio data buffer
            constexpr ma_uint32 channels = 1;   // 1 = mono, 2 = stereo
            bufferConfig = ma_audio_buffer_config_init(
                ma_format_f32,                  // Standardized value range from -1.0f to 1.0f matching std::vector<float>
                channels,                       // Number of channels
                audioStream.size() / channels,  // Total number of frames
                audioStream.data(),             // Pointer to memory in the vector
                NULL                            // No custom storage allocation required
            );
            // Initialize audio data buffer
            result = ma_audio_buffer_init(&bufferConfig, &audioBuffer);
            if (result != MA_SUCCESS) {
                msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isError, "Could not initialize audio buffer!");
            }
            // Config audio output device
            deviceConfig = ma_device_config_init(ma_device_type_playback);
            deviceConfig.playback.format   = ma_format_f32; // Standardized value range from -1.0f to 1.0f
            deviceConfig.playback.channels = channels;
            deviceConfig.sampleRate        = audioSampleRate;
            deviceConfig.dataCallback      = data_callback;
            deviceConfig.pUserData         = &audioBuffer;
            // Initialize audio output device
            if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
                ma_audio_buffer_uninit(&audioBuffer);
                msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isError, "Failed to open playback device!");
            }
            // Config audio output volume
            ma_device_set_master_volume_db(&device, outputVolume);
            // Start audio playback on sound device
            msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Transfering audio file to target...");
            if (ma_device_start(&device) != MA_SUCCESS) {
                ma_device_uninit(&device);
                ma_audio_buffer_uninit(&audioBuffer);
                msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isError, "Failed to start playback device!");
            }
            // Show progress bar
            msgHandler.progressBar(audioDuration);
            // Clean up audio interface
            ma_device_uninit(&device);
            ma_audio_buffer_uninit(&audioBuffer);
            msgHandler.sendMessage("Audio output", 0, 0, ConsoleOutput::MessageType::isMessage, "Audio data transfer successful.");
        }
#pragma endregion

#pragma region Save audiostream to wav file
        if (!PlayAudio || additionalFile) {
            msgHandler.sendMessage(outputFilePath, 0, 0, ConsoleOutput::MessageType::isMessage, "Store data to wav file...");

            // 1. Zielformat anhand von audioResolution bestimmen
            ma_format targetFormat = ma_format_s16;
            switch (audioResolution) {
                case 8:  targetFormat = ma_format_u8;  break; // 8-Bit WAV ist immer unsigned
                case 16: targetFormat = ma_format_s16; break;
                case 24: targetFormat = ma_format_s24; break;
                case 32: targetFormat = ma_format_f32; break;
            }

            constexpr ma_uint32 channels = 1;
            ma_uint64 totalFrames = audioStream.size() / channels;

            // 2. Encoder konfigurieren und Datei öffnen
            ma_encoder_config encoderConfig = ma_encoder_config_init(
                ma_encoding_format_wav,
                targetFormat,
                channels,
                audioSampleRate
            );

            ma_encoder encoder;
            if (ma_encoder_init_file(outputFilePath.c_str(), &encoderConfig, &encoder) != MA_SUCCESS) {
                msgHandler.sendMessage(outputFilePath, 0, 0, ConsoleOutput::MessageType::isError, "Failed to initialize wav encoder!");
            }

            // 3. Zielpuffer für die konvertierten Bytes reservieren
            ma_uint32 bytesPerFrame = ma_get_bytes_per_frame(targetFormat, channels);
            std::vector<uint8_t> convertedBuffer(totalFrames * bytesPerFrame);

            // 4. Von f32 (audioStream) in targetFormat (convertedBuffer) konvertieren
            ma_pcm_convert(convertedBuffer.data(),
                           targetFormat,
                           audioStream.data(),
                           ma_format_f32,
                           totalFrames,
                           ma_dither_mode_none);

            // 5. Konvertierte Frames in die WAV-Datei schreiben
            ma_uint64 framesWritten = 0;
            ma_result writeResult = ma_encoder_write_pcm_frames(
                &encoder,
                convertedBuffer.data(),
                totalFrames,
                &framesWritten
            );

            // 6. Encoder sauber schließen (schreibt die finale Dateigröße in den WAV-Header)
            ma_encoder_uninit(&encoder);

            if (writeResult != MA_SUCCESS) {
                msgHandler.sendMessage(outputFilePath, 0, 0, ConsoleOutput::MessageType::isError, "Failed to write audio frames to wav file!");
            } else {
                msgHandler.sendMessage(outputFilePath, 0, 0, ConsoleOutput::MessageType::isMessage, std::format("Successfully saved to file."));
            }
        }
#pragma endregion



#pragma region Exit program
        msgHandler.sendMessage("General", 0, 0, ConsoleOutput::MessageType::isMessage, "Exit program.");
        return 0;
#pragma endregion
    }
    catch(const FaultHandler& e) {
        return 1;
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}