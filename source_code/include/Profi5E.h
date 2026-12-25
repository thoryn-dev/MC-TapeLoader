// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <stdint.h>
#include "AudioCodec.h"
#include "HexParser.h"

class Profi5E {
    public:
        Profi5E(AudioCodec&, hexFileHandler&);
        ~Profi5E();
        void SendData(int, uint16_t, uint16_t, uint16_t);
    private:
        AudioCodec& audioCodec;
        hexFileHandler& hexStream;
        void encodeBit(bool);
        void encodeByte(uint8_t);
        bool evenOddByte(uint8_t);
};