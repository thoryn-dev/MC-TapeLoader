![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-lightgrey.svg)
[![GitHub License](https://img.shields.io/badge/License-GPL_3.0_or_later-blue.svg)](LICENSE)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17%2F20-blue.svg)

🇩🇪[Deutsche Version der Readme](README.de.md)

# TapeLoader for Various Microprocessor Boards

<div align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logos/logo-git-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/logos/logo-git-light.svg">
    <img alt="Project Logo" src="assets/logos/logo-git-light.svg" width="450">
  </picture>
</div>

A program for converting HEX files into audio files to transfer them to various microprocessor boards via the audio/cassette interface.

## Background

Some time ago, a Profi-5E by Kammerer unexpectedly crossed my path. Out of curiosity, I subsequently fell down the single-board computer rabbit hole. 😅 I spent some time programming the Profi-5E and later also set my sights on other boards, such as the KIM-1 and LC-80. All of these boards share one drawback: the cumbersome process of entering programs via the built-in keypad. However, they also share another feature: a cassette interface for loading programs from an audio source.

This gave me the crazy idea to write the assembly/HEX code on a PC, convert it into an audio file, and transfer it to the board via the sound card. To achieve this, I thoroughly studied the Profi-5E interface and began writing a program in C++. It started out as a quick-and-dirty weekend project just for the fun of it. Following an inspiring discussion on the [VzEkC e.V. Forum](https://classic-computing.de), support for additional platforms followed. It is still a hobby project, but I figured this tool might be interesting for fellow microprocessor enthusiasts—which is why this repository exists.

Work is still in progress. 👨🏻‍💻

## Features

- **Lightweight Program:** A command-line tool controlled entirely via parameters with no external dependencies.
- **Multiple Transfer Protocols:** Select target platforms using command-line parameters.
- **Multiple Output Options:** Export a **WAV** file or transmit the program directly through the **sound card**.
- **Platform-Independent Audio Output:** By utilizing [`miniaudio`](https://github.com/mackron/miniaudio), no OS-specific system functions are required to output the audio track.
- **Supported Platforms:**
    - Profi-5E (tested on the device)
    - KIM-1 (tested with [Retrofixer KIM-1 Emulator](https://retrofixer.it/en/kim-1/))
    - MPF-1 (not tested yet)
    - LC-80 (tested with [JKCEMU Emulator](http://www.jens-mueller.org/jkcemu/))

Since I myself spent considerable time understanding the individual protocols and subsequently testing and troubleshooting them, I have documented the most important findings for each board in the file [technical-details.md](docs/technical-details.md). Unfortunately, not all descriptions are very informative, if any are even present.

## 💻 VS Code IDE Integration

If you prefer a complete, ready-to-use development environment instead of invoking TapeLoader manually via the command line, check out the official [Retro Microcomputer VS Code Toolchain](https://github.com/thoryn-dev/MC-TapeLoader-VSCode-Toolchain):
* **Zero-Install & Cross-Platform:** Comes pre-bundled with MC-TapeLoader and the Macroassembler AS (asl) for both Linux and Windows.
* **1-Click Workflow:** Build HEX files, export WAV files, or transfer your code directly to your board via status bar buttons (✓ Build, ↓ WAV, ➔ Upload).
* **Multi-CPU Support:** Ready for 8085 (Profi-5E), Z80 (MPF-1, LC-80), and 6502 (KIM-1) with syntax highlighting.

## ⚙️ Usage

The program is invoked and operated entirely via the command line. TapeLoader converts the input file (HEX file) into an audio track. This audio track can be saved as a WAV file or optionally played back directly through the sound card. TapeLoader displays various metadata regarding the input file and audio output. In the event of an error, plain-text error messages indicating the cause are printed.

TapeLoader's behavior is fully controlled via command-line parameters. Using these parameters, TapeLoader can also be integrated into a script or an IDE, allowing data transfers to a microcomputer board directly from your development environment.

### Command-Line Parameters

Example of a valid invocation:

```text
~$ ./TapeLoader -i program.hex -t 1 -s 48000 -r 8 -a
```

This starts TapeLoader, processes the file `program.hex` in the current directory, sets the target platform to MPF-1, the sample rate to 48 kHz, and the resolution to 8-bit. The `-a` parameter ensures that the audio track is also played back via the sound card.

Below is a list of all parameters and their possible values. Parameters that fall back to a default value when omitted are marked accordingly.

```text
-i, --inputfile <FILE>  Path to the HEX file
-o, --outputfile <FILE> Path to the WAV file
-t, --target            Selects the target platform for the transfer
                          0 = Profi-5E/50E (default)
                          1 = MPF-1
                          2 = KIM-1
                          3 = LC-80
-p, --programnumber     Program number to be transmitted along with the data
-g, --gain              Volume for soundcard playback with
                        range from 0.0 to -60.0 dBFS
                        (default: -10.0 dBFS)
-s, --samplerate        Sample rate for the WAV output file
                           22050 kHz
                           44100 kHz (default)
                           48000 Hz
                           96000 Hz
                          192000 Hz
-r, --resolution        Resolution for the WAV output file
                           8 bit
                          16 bit (default)
                          24 bit
                          32 bit
-a, --audioout          Outputs the audio track directly to the sound card
-w, --wavfile           Also stores WAV file despite soundcard output
-d, --directout         Start audio output without confirmation
-h, --help              Displays the help text for the parameters
-v, --version           Displays the current version of the program
```

If `-i` and `-o` are not provided as parameters, the program expects `data.hex` as the input file in the current directory and saves the output file as `data.wav` in the same directory.

### Return status messages

TapeLoader outputs status messages to the terminal during execution. There are two types of messages. The first type relates to files and displays the position (line and column number) of the error within the file, along with a message text. The second type outputs, for example, "Audio output" instead of a filename. This message relates to the audio interface. The exact structure of the output is described below.

`[/build/profi_5e.hex]:(14)(0):error:Invalid HEX record length.`

- `[/build/profi_5e.hex]` - The file in which the error occurred.
- `(14)(0)` - The first number indicates the row number, the second number the column number.
- `error` - Type and severity of the report.
- `Invalid HEX record length.` - Detailed report text.

There are 5 types of severity:

- `error` - A serious error that will cause the program to crash.
- `warning` - A warning that does not cause the program to terminate.
- `info` - Information that should be displayed in the IDE.
- `message` - General message for the user that is only displayed in the terminal.
- `data` - Output of data for information or further processing, such as the metadata of the HEX file.

---

## 🐞 Known Bugs and Missing Features

- (Bug) Loading programs with segmented memory addresses is currently not supported.
- (Missing Feature) Checksum verification for the HEX file cannot be disabled (e.g., to load manually modified files).

## 🛣️ Roadmap

Even though this is currently just a hobby project, there are still a few goals I would like to achieve:

- Gradually clean up, properly structure, and improve the codebase
- Potentially add a lightweight graphical user interface (GUI)
- Add support for additional microcomputer platforms
- a decoder for received data in order to read hex data back from the board

I will document ongoing progress in the [changelog](changelog.md) file.

I have already reached two major **milestones**:

1. TapeLoader compiles for both Linux and Windows and has already been tested on Windows.
2. With the integration of the `miniaudio` library, TapeLoader is completely independent of OS-specific APIs for audio output.

---

## ⚖️ License and Copyright

### Source Code

The source code of this project is licensed under the **GNU General Public License Version 3 (GPLv3)**. See the [LICENSE](LICENSE) file for further details.

### Documentation and Images

All documentation, descriptions, images, and graphics created by me (located in the `docs/` and `assets/images` directories) are licensed under **Creative Commons CC BY-SA 4.0**. See the [LICENSE](CC-BY-SA-4.0) file for further details.

### Project Logo

The project logos (located in the `assets/logos/` directory) are **copyrighted © 2026 M. Fiedler (thoryn-dev)**. All rights reserved.
You may not copy, modify, distribute, or use the logos without explicit prior written permission, except when directly referencing this project (e.g., in links or articles about this program).

