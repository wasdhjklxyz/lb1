// nu2api/nu3d/unk_00695a60.cpp: TU of unknown name, the CRC16 class. It is a
// file of its own in the Mac version.

#include "crc16_unk.h"

// The class stands before the header statics.
extern u32 CRC16TablePC[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderManagerHLSL.cpp
CRC16::CRC16() {
    for (i32 i = 0; i < 256; ++i) {
        i32 value = 0;
        u32 input = i << 8;
        for (i32 bit = 0; bit < 8; ++bit) {
            if ((value ^ input) & 0x8000) {
                value = (value << 1) ^ 0x1021;
            } else {
                value <<= 1;
            }
            input <<= 1;
            value &= 0xffff;
        }
        CRC16TablePC[i] = value;
    }
}

// from saga-pc nu2api/CRC16.cpp
u32 CRC16::hash(const unsigned char *data, i32 length) {
    i32 crc = 0xffff;
    for (i32 i = 0; i < length; ++i) {
        crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *data++) & 0xff]) & 0xffff;
    }
    return crc;
}

// from saga-pc nu2api/CRC16.cpp
u32 CRC16::hashInverse(const unsigned char *data, i32 length) {
    data += length;
    i32 crc = 0xffff;
    for (i32 i = 0; i < length; ++i) {
        crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *--data) & 0xff]) & 0xffff;
    }
    return crc;
}

#include "../numath/nuinline_unk.h"

u32 CRC16TablePC[256] = {0};
// Constructed at start-up to fill the table.
CRC16 g_unk00ad3030;
