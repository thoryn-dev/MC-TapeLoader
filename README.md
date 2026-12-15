![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-lightgrey.svg)
[![GitHub License](https://img.shields.io/badge/License-GPL_3.0_or_later-blue.svg)](LICENSE)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17%2F20-blue.svg)

🇩🇪[German Version of Readme](README.de.md)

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

A while ago, a Profi-5E by Kammerer unexpectedly fell into my lap. Without realizing it, I tumbled right down the rabbit hole of single-board computers. 😅 I spent some time programming it as well as other boards like the KIM-1 and the LC-80. All of these boards share one drawback—the tedious process of entering programs via the built-in keypad—but they also share another feature: a cassette interface for loading programs from an audio source.

That sparked the crazy idea of writing the program on a PC, converting it into an audio file, and loading it onto the board via the sound card. To make this work, I delved deeply into the Profi-5E's interface and started writing a program in C++. It began as more of a quick-and-dirty weekend project just for the fun of it. Following an inspiring discussion on the VzEkC forum, support for additional platforms followed. It is still a hobby project, but I figured this tool might be of interest to fellow microprocessor enthusiasts—which is why this repository exists.

Work is still in progress. 👨🏻‍💻

## Features

- **Lightweight C++ Program:** Operable via the command line
- **Multiple Transfer Protocols:** Platform selection via command-line parameters
- **Flexible Output Options:** Export as a `*.WAV` file or transmit the program directly via the `sound card`
- **Supported Platforms:**
    - Profi-5E
    - KIM-1
    - MPF-1

## 📝 Documentation

I will try to document the individual transfer protocols in detail, especially the parts I figured out through reverse engineering.

---


## 🛣️ Roadmap

Even though I'm only working on the project sporadically at the moment, there are a few things I want to achieve:

- Clean up the program piece by piece, structure it well, and improve it
- Add new platforms
- Add a lightweight graphical user interface
- Make the program cross-platform compatible with Linux and Windows.

I will document all progress in the [changelog](changelog.md) file.

---

## ⚖️ License and Copyright

### Source Code

The source code of this project is licensed under the **GNU General Public License Version 3 (GPLv3)**. See the [LICENSE](LICENSE) file for further details.

### Documents and Images

All documentation, descriptions, images, and graphics created by me (located in the `docs/` and `assets/images/` directorys) are licensed under the **Creative Commons CC BY-SA 4.0** license.

### Project Logo

The project logos (located in the `assets/logos/` directory) are **protected by copyright © 2026 M. Fiedler (thoryn-dev)**. All rights reserved.
You may not copy, modify, distribute, or use the logos without explicit prior written permission, except when making direct reference to this project (e.g., in links or articles about this repository).
