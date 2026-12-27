/*
 * Part of puppet.cpp: the label in the options of a clip, "label:options", as a name.
 * matching device: -fno-sched-interblock keeps both additions of the loop where they are written.
 */
#include "game/types.h"

extern "C" simd::Octaword Octaword_fromText(const char *text);

/* 0 if the label has more than 31 letters. Nothing calls it. */
extern "C" s32 clipText_readLabel(simd::Octaword *out, const u8 *text)
{
    s8 label[32];
    s8 *end = label;
    label[31] = 0;
    for (;;) {
        u8 letter = *text;
        /* matching device: keeps the instructions around it in order. */
        asm volatile("" ::: "memory");
        if ((s8)letter != ':') {
            *end++ = letter;
            if (label[31] != 0)
                return 0;
            /* matching device: keeps the addition behind the test. */
            asm("" : "+r"(text));
            ++text;
        } else {
            *end = 0;
            *out = Octaword_fromText((const char *)label);
            return 1;
        }
    }
}
