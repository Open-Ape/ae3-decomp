#include "common.h"

typedef struct {
    u8 pad[4];
    u8 stride;
    u8 pad5;
    u16 count;
    u16 *keys;
} Keys;

typedef struct {
    u8 pad[0x14];
    u16 count;
    u8 pad16[6];
    Keys *keys;
    u8 pad20[4];
    f32 *table;
} Track;

u16 *I3dMotionTrack_findKey(Keys *, f32 *, f32);
s32 I3dMotionData_sampleKey(u16 *, u8 *, s32, Track *, f32);

/* Calculates the posture of every track of a motion file, with a time of its own for each track. No caller in the game. */
void I3dMotionData_sampleAtTimes(Track *track, u8 *out, f32 *times, s32 mode)
{
    u16 count = track->count;
    if (count != 0) {
        u8 *dst = out;
        f32 *time = times;
        s32 left = count;
        s32 offset = 0;
        do {
            Keys *key;
            left--;
            key = (Keys *)((u8 *)track->keys + offset);
            offset += sizeof(Keys);
            I3dMotionData_sampleKey(I3dMotionTrack_findKey(key, track->table, *time), dst, mode, track, *time);
            dst += 0x30;
            time++;
        } while (left != 0);
    }
}
