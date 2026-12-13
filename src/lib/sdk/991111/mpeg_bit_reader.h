#ifndef MPEG_BIT_READER_H
#define MPEG_BIT_READER_H

#include "common.h"

typedef struct {
    u64 buffer, consumed;
    const u8 *origin;
    const u8 *next;
    int bits;
    const u8 *begin, *end;
    int ringSize;
} BitReader;

static inline void skip(BitReader *r, int count)
{
    r->buffer <<= count;
    r->bits -= count;
    while (r->bits <= 56) {
        r->buffer |= (u64)*r->next++ << (56 - r->bits);
        if (r->next >= r->end)
            r->next = r->begin;
        r->bits += 8;
    }
    r->consumed += count;
}

static inline unsigned peek(BitReader *r, int width)
{
    return r->buffer >> (64 - width);
}

typedef struct {
    u32 clockExtension;
    u32 clockLow, clockHigh;
    int hasSystemHeader;
} MpegPackHeader;

int _system_header(BitReader *, MpegPackHeader *);
int _pack_header(BitReader *, MpegPackHeader *);

static inline u32 readBits(BitReader *r, int width)
{
    u32 value = peek(r, width);
    skip(r, width);
    return value;
}

#endif
