// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2023-2026 M. Fiedler (thoryn-dev)

#pragma once
#include <stdint.h>
#include "AudioCodec.h"
#include "HexParser.h"

class KIM1 {
    public:
        KIM1(AudioCodec&, std::vector<uint8_t>&);
        ~KIM1();
        void SendData(int, uint16_t, uint16_t, uint16_t);
    private:
        AudioCodec& audioCodec;
        std::vector<uint8_t>& dataStream;
        void encodeBit(bool);
        void encodeByte(uint8_t);
        void encodeHex(const uint8_t);
        bool evenOddByte(uint8_t);
};