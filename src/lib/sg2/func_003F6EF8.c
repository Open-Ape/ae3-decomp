#include "common.h"

/* The 120-byte copy and the two indexed reads suggest a 30-word descriptor. */
typedef struct {
    s32 words[30];
} Info;

s32 Sg2ExStAdpcmOpenFake(void *);

s32 func_003F6EF8(u8 *p, Info *info, s32 a, s32 b, s32 c, s32 d)
{
    s32 i;
    u8 *q;

    *(Info *)(p + 0x28) = *info;
    /* matching device: load the initial level in t2 before advancing the pair pointer. */
    register s32 level asm("t2") = 100;
    *(s32 *)(p + 0x230) = a;
    *(s32 *)(p + 0x234) = b;
    *(s32 *)(p + 0x238) = c;
    *(s32 *)(p + 0x23C) = d;
    *(s32 *)(p + 0x2D8) = 0;
    *(s32 *)(p + 0x2DC) = 0;
    *(s32 *)(p + 0x240) = (u32)info->words[4] << 11;
    *(s32 *)(p + 0x244) = (u32)info->words[5] << 11;
    q = p;
    for (i = 7; i >= 0; i--, q += 8) {
        *(s32 *)(q + 0x24C) = level;
        *(s32 *)(q + 0x250) = level;
    }
    *(s32 *)(p + 0x2CC) = 100;
    return Sg2ExStAdpcmOpenFake(p);
}
