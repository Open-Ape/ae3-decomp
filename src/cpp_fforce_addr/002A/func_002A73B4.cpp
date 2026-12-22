/* matching device: -fforce-addr keeps the constant addresses in registers. */
#include "common.h"

/* Animation counters and their lengths; the meaning of each slot is inferred from its updates. */
struct Display {
    u8 pad0[0x28];
    f32 lengths[8];
    f32 frames[8];
    u8 pad68[0x120];
    s32 state;
    u8 pad18C[0x20];
    f32 entryLengths[3];
    f32 entryFrames[3];
    u8 pad1C4[0xC];
    f32 exitLengths[3];
    f32 exitFrames[3];

    f32 &length(s32 i) { return lengths[i]; }
    f32 &frame(s32 i) { return frames[i]; }
};

static inline f32 Max(f32 a, f32 b) { return a >? b; }

extern "C" void func_002A36FC(Display *, u8);

extern "C" void func_002A73B4(Display *d)
{
    if ((d->state != 4 && d->state != 5) & (d->state != 7)) {
        for (s32 i = 0; i < 4; ++i) {
            if (d->frame(i) >= d->length(i))
                d->frame(i) = d->length(i);
            else
                d->frame(i) += 1.0f;
        }
    }

    if (d->state == 0) {
        d->frames[5] = d->frames[3];
        d->frames[6] = 0.0f;
        d->frames[7] = 0.0f;
    } else if (d->state == 4) {
        if ((s32)d->frames[5] >= 20)
            d->frames[5] = 0.0f;
        for (s32 i = 0; i < 8; ++i) {
            d->frame(i) -= 1.0f;
            if (d->frame(i) <= 0.0f)
                d->frame(i) = 0.0f;
        }
    } else if (d->state == 1) {
        if ((s32)d->frames[5] == 22)
            d->frames[5] = 10.0f;
        d->frames[5] -= 1.0f;
        if (d->frames[5] <= 10.0f)
            d->frames[5] = 10.0f;
        d->frames[6] -= 1.0f;
        if (d->frames[6] <= 0.0f)
            d->frames[6] = 0.0f;
        d->frames[7] -= 1.0f;
        if (d->frames[7] <= 0.0f)
            d->frames[7] = 0.0f;
    } else if (d->state == 2) {
        d->frames[5] += 1.0f;
        if (d->frames[5] >= 20.0f)
            d->frames[5] = 20.0f;
        d->frames[6] += 1.0f;
        if (d->frames[6] >= d->lengths[6])
            d->frames[6] = d->lengths[6];
        d->frames[7] -= 1.0f;
        if (d->frames[7] <= 0.0f)
            d->frames[7] = 0.0f;
    } else if (d->state == 3) {
        if ((s32)d->frames[5] == 10)
            d->frames[5] = 21.0f;
        d->frames[5] += 1.0f;
        if (d->frames[5] >= d->lengths[5])
            d->frames[5] = d->lengths[5];
        d->frames[7] += 1.0f;
        if (d->frames[7] >= d->lengths[7])
            d->frames[7] = d->lengths[7];
        d->frames[6] -= 1.0f;
        if (d->frames[6] <= 0.0f)
            d->frames[6] = 0.0f;
    } else if (d->state == 5) {
        if ((s32)d->frames[5] >= 20)
            d->frames[5] = 0.0f;
        for (s32 i = 0; i < 8; ++i) {
            d->frame(i) -= 1.0f;
            if (d->frame(i) <= 0.0f)
                d->frame(i) = 0.0f;
        }
        d->entryFrames[0] += 1.0f;
        if (d->entryFrames[0] >= d->entryLengths[0])
            d->entryFrames[0] = 0.0f;
        d->entryFrames[1] += 1.0f;
        if (d->entryFrames[1] >= d->entryLengths[1])
            d->entryFrames[1] = d->entryLengths[1];
        d->entryFrames[2] += 1.0f;
        if (d->entryFrames[2] >= d->entryLengths[2])
            d->entryFrames[2] = d->entryLengths[2];
    } else if (d->state == 6) {
        d->frames[5] = d->lengths[5];
        d->frames[7] += 1.0f;
        if (d->frames[7] >= d->lengths[7])
            d->frames[7] = d->lengths[7];
        d->frames[6] = 0.0f;
        d->entryFrames[0] += 2.0f;
        if (d->entryFrames[0] >= d->entryLengths[0])
            d->entryFrames[0] = d->entryLengths[0];
        d->entryFrames[1] -= 2.0f;
        if (d->entryFrames[1] <= 0.0f)
            d->entryFrames[1] = 0.0f;
        d->entryFrames[2] = Max(0.0f, d->entryFrames[2] - 2.0f);
        s32 entered = d->entryFrames[0] >= d->entryLengths[0];
        s32 cleared = d->entryFrames[1] <= 0.0f;
        if (entered & cleared) {
            d->state = 3;
            func_002A36FC(d, 0);
        }
    } else if (d->state == 7) {
        if ((s32)d->frames[5] >= 20)
            d->frames[5] = 0.0f;
        for (s32 i = 0; i < 8; ++i) {
            d->frame(i) -= 1.0f;
            if (d->frame(i) <= 0.0f)
                d->frame(i) = 0.0f;
        }
        d->exitFrames[0] += 1.0f;
        if (d->exitFrames[0] >= d->exitLengths[0])
            d->exitFrames[0] = d->exitLengths[0];
        d->exitFrames[1] += 1.0f;
        if (d->exitFrames[1] >= d->exitLengths[1])
            d->exitFrames[1] = d->exitLengths[1];
        d->exitFrames[2] += 1.0f;
        if (d->exitFrames[2] >= d->exitLengths[2])
            d->exitFrames[2] = d->exitLengths[2];
    } else if (d->state == 8) {
        d->frames[5] = d->lengths[5];
        d->frames[7] += 1.0f;
        if (d->frames[7] >= d->lengths[7])
            d->frames[7] = d->lengths[7];
        d->frames[6] = 0.0f;
        d->exitFrames[0] += 1.0f;
        if (d->exitFrames[0] >= d->exitLengths[0])
            d->exitFrames[0] = 0.0f;
        d->exitFrames[1] += 1.0f;
        if (d->exitFrames[1] >= d->exitLengths[1])
            d->exitFrames[1] = 0.0f;
        d->exitFrames[2] += 1.0f;
        if (d->exitFrames[2] >= d->exitLengths[2])
            d->exitFrames[2] = 0.0f;
        if ((d->exitFrames[0] <= 0.0f) & (d->exitFrames[1] <= 0.0f) & (d->exitFrames[2] <= 0.0f)) {
            d->state = 3;
            func_002A36FC(d, 0);
        }
    }

    if (d->lengths[4] <= d->frames[4])
        d->frames[4] = 0.0f;
    else
        d->frames[4] += 1.0f;
}
