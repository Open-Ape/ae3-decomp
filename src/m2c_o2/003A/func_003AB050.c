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

u16 *func_003AC068(Keys *, f32 *, f32);
s32 func_003ABF68(u16 *, u8 *, s32, Track *, f32);

void func_003AB050(Track *track, u8 *out, f32 *times, s32 mode)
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
            func_003ABF68(func_003AC068(key, track->table, *time), dst, mode, track, *time);
            dst += 0x30;
            time++;
        } while (left != 0);
    }
}
