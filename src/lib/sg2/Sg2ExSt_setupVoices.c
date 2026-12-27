#include "common.h"

/* Inferred from the per-channel offsets and the two banks of 24 voices. */
typedef struct {
    s32 voice;
    u32 format;
    u32 start, size, source, stride;
} Channel;

typedef struct {
    s32 state, reserved, flags, gapC;
    Channel channel;
    struct Format {
        u8 header[4];
        union {
            s32 word;
            struct { s16 sample, channels; } fields;
        } data;
    } format;
    u8 gap30[0x50];
    s32 enabled[8];
    u64 mask;
    u8 gapA8[0x188];
    u32 start, size, source, stride;
} Stream;

extern s32 D_00746EF0[48];
u64 __udivdi3(u64, u64);
u64 __umoddi3(u64, u64);
void Sg2Slot_enableReverb(u32, s32);
void Sg2Slot_disableReverb(u32, s32);
s32 Sg2StreamVoice_open(void *);

s32 Sg2ExSt_setupVoices(Stream *p)
{
    u64 on[2], off[2];
    s32 i;
    struct Format *fmt = &p->format;
    s32 count = fmt->data.fields.channels;
    s32 step = 2048 / count;
    u64 voice = 0;

    on[0] = on[1] = 0;
    off[0] = off[1] = 0;
    for (i = 0; i < count; ++i) {
        s32 first, end, j;

        p->channel.start = p->start + step * i;
        p->channel.size = p->size;
        p->channel.source = p->source + p->stride * i;
        p->channel.stride = p->stride;
        if (p->flags & 0x40) {
            first = 24;
            end = 48;
        } else {
            first = 0;
            end = 24;
        }
        for (j = first; j < end; ++j) {
            if (D_00746EF0[j] == 1) {
                voice = j;
                D_00746EF0[j] = 2;
                break;
            }
        }
        if (j == end)
            return -1;
        p->channel.voice = voice;
        p->channel.format = fmt->data.word;
        /* matching device: use a word offset to keep the flag load after the format store. */
        if (*(s32 *)((u8 *)p + 0x80 + 4 * i))
            on[(s32)__udivdi3(voice, 24)] |= 1 << (s32)__umoddi3(voice, 24);
        else
            off[(s32)__udivdi3(voice, 24)] |= 1 << (s32)__umoddi3(voice, 24);
        Sg2StreamVoice_open(&p->channel);
        p->mask |= 1ULL << (s32)voice;
    }
    for (i = 0; i < 2; ++i) {
        if (on[i])
            Sg2Slot_enableReverb(i, on[i]);
        if (off[i])
            Sg2Slot_disableReverb(i, off[i]);
    }
    p->state = 1;
    return 0;
}
