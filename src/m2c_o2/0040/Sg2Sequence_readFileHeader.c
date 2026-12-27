// Sg2Sequence_readFileHeader (Sg2): checks a standard MIDI file header chunk body ("MThd" already read): length 6, format 0,
// one track; stores the time division as a double at +0x38 and advances the read pointer past the header.
#include "common.h"

typedef struct {
    u8 pad0[0x38];
    double division;
    u8 pad40[0x20];
    u8 *p;
} SeqState;

double litodp(s32 x);

s32 Sg2Sequence_readFileHeader(SeqState *s)
{
    u8 *p = s->p;
    u32 len = (p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7];
    u32 format = (p[8] << 8) | p[9];
    u32 ntracks = (p[10] << 8) | p[11];
    u32 div = (p[12] << 8) | p[13];

    s32 ret = -1;

    if (len == 6 && format == 0 && ntracks == 1) {
        s->division = litodp(div);
        s->p = p + 14;
        ret = 0;
    }
    return ret;
}
