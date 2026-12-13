#include "mpeg_bit_reader.h"

int _system_header(BitReader *r, MpegPackHeader *p)
{
    skip(r, 56);
    skip(r, 40);
    while (peek(r, 1) == 1)
        skip(r, 24);
    return 1;
}
