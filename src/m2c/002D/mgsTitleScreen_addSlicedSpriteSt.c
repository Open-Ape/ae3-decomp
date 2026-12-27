#include "common.h"
#include "m2c_macros.h"

/* The 0x30-byte stride and fixed-point coordinates suggest twelve sprite pairs. */
void *mgsTitleScreen_addSlicedSpriteSt(u8 *packet, s32 color, f32 x0, f32 y0, f32 s0, f32 t0,
                    f32 x1, f32 y1, f32 s1, f32 t1)
{
    f32 right;
    f32 x;
    f32 left;
    f32 nextS;
    f32 stepX;
    f32 stepS;
    s32 top;
    s32 bottom;
    s32 remaining;
    u8 *pair;

    pair = packet + 0x10;
    remaining = 10;
    stepX = (x1 - x0) * (1.0f / 12.0f);
    stepS = (s1 - s0) * (1.0f / 12.0f);
    M2C_FIELD(packet, s64 *, 8) = 0xF52D21;
    M2C_FIELD(packet, s64 *, 0) = (s64) ((0x19ULL << 0x3A) | 0x800C);

    do {
        nextS = s0 + stepS;
        M2C_FIELD(pair, f32 *, 8) = s0;
        remaining -= 1;
        M2C_FIELD(pair, s32 *, 0) = color;
        x = x0 + 2048.0f;
        M2C_FIELD(pair, s32 *, 0x14) = 0;
        M2C_FIELD(pair, s32 *, 0x24) = 0;
        top = (s32) ((y0 + 2048.0f) * 16.0f);
        left = x * 16.0f;
        right = (x + stepX) * 16.0f;
        s0 = nextS;
        bottom = (s32) ((y1 + 2048.0f) * 16.0f);
        x0 += stepX;
        M2C_FIELD(pair, s16 *, 0x12) = (s16) top;
        M2C_FIELD(pair, f32 *, 4) = 1.0f;
        M2C_FIELD(pair, f32 *, 0xC) = t0;
        M2C_FIELD(pair, f32 *, 0x18) = nextS;
        M2C_FIELD(pair, f32 *, 0x1C) = t1;
        M2C_FIELD(pair, s16 *, 0x22) = (s16) bottom;
        M2C_FIELD(pair, s16 *, 0x10) = (s16) (s32) left;
        M2C_FIELD(pair, s16 *, 0x20) = (s16) (s32) right;
        pair += 0x30;
    } while (remaining >= 0);

    M2C_FIELD(pair, s32 *, 0) = color;
    M2C_FIELD(pair, s16 *, 0x12) = (s16) top;
    M2C_FIELD(pair, f32 *, 4) = 1.0f;
    M2C_FIELD(pair, f32 *, 8) = nextS;
    M2C_FIELD(pair, s16 *, 0x22) = (s16) bottom;
    M2C_FIELD(pair, s32 *, 0x14) = 0;
    M2C_FIELD(pair, f32 *, 0xC) = t0;
    M2C_FIELD(pair, f32 *, 0x18) = s1;
    M2C_FIELD(pair, s32 *, 0x24) = 0;
    M2C_FIELD(pair, f32 *, 0x1C) = t1;
    M2C_FIELD(pair, s16 *, 0x10) = (s16) (s32) ((x0 + 2048.0f) * 16.0f);
    M2C_FIELD(pair, s16 *, 0x20) = (s16) (s32) ((x1 + 2048.0f) * 16.0f);
    /* matching device: finish the final pair before advancing the packet pointer. */
    __asm__ volatile("" ::: "memory");
    return pair + 0x30;
}
