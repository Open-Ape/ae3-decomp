// MotionLayers_construct_base and MotionLayers_construct: constructor (base-object and complete-object copies) of a table that owns an
// array of `count` entries of 0x160 bytes.
#include "common.h"
typedef unsigned int size_t;

void *operator new[](size_t);

extern "C" {
extern f32 game_pictureRate;
extern f32 D_00697000;
extern void motion_setFrameRate(f32);
}

struct MotionPlayer {
    u8 pad000[0x160];
    MotionPlayer() throw();
};

struct EntryArray {
    MotionPlayer *entries;
    EntryArray() {}
    void operator=(MotionPlayer *p) { entries = p; }
};

struct MotionLayers {
    s32 f00;
    s32 count;
    EntryArray entries;
    f32 f0C;
    u8 f10;
    MotionLayers(s32 n);
    MotionPlayer *Allocate(s32 n)
    {
        MotionPlayer *p = new MotionPlayer[n];
        f10 = 0;
        return p;
    }
};

MotionLayers::MotionLayers(s32 n) : f00(0), count(n)
{
    entries = Allocate(n);
    motion_setFrameRate(game_pictureRate);
    f0C = D_00697000;
}
