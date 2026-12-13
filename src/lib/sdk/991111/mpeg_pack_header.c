#include "mpeg_bit_reader.h"

int _pack_header(BitReader *r, MpegPackHeader *p)
{
    u32 high, middle, low, stuffing, i;
    skip(r, 34);
    high = readBits(r, 3);
    skip(r, 1);
    middle = readBits(r, 15);
    skip(r, 1);
    low = readBits(r, 15);
    skip(r, 1);
    p->clockExtension = readBits(r, 9);
    skip(r, 30);
    stuffing = readBits(r, 3);
    p->clockLow = (high << 30) | (middle << 15) | low;
    p->clockHigh = high >> 2;
    for (i = 0; i < stuffing; i++)
        skip(r, 8);
    if (peek(r, 32) == 0x1bb) {
        p->hasSystemHeader = 1;
        _system_header(r, p);
    } else {
        p->hasSystemHeader = 0;
    }
    return 1;
}
