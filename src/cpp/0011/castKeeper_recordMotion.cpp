/* Records the pose of one actor into its key track until the clip ends or the track is full. */
#include "common.h"

struct Point;

/* A reference to one lane of a point. */
struct Lane {
    Point *const point;
    const s32 index;

    Lane(Point *p, s32 i) : point(p), index(i) {}
    operator f32() const;
};

struct Point {
    u128 q;

    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 shifted;
    f32 value;
    /* matching device: shift the requested word down after the three EE delay slots. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(point->q));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

struct Key {
    f32 x, z;
    f32 dirX, dirZ;
    f32 time;
    s16 clip;
};

/* matching device: the key pointers are read as the second word of a pair, which keeps the address
   of the pair in a register as in the game. */
struct Track {
    s32 unk0;
    Key *keys;
};

struct Cast {
    u8 pad0[0x60];
    s32 tracks[1]; /* word 0 is unknown, the key pointers of the actors follow */
};

#define TRACK(cast, index) ((Track *)&(cast)->tracks[index])

extern "C" {
/* matching device: the definitions return the quadword itself; here it is wrapped to read its lanes. */
Point castKeeper_getActorPosition(Cast *, s32);
Point castKeeper_getActorDirection(Cast *, s32);
/* matching device: the definition has three arguments and ignores the playback rate passed in f12. */
f32 castKeeper_playMotion(Cast *, s32, s32, f32);
}

extern "C" s32 castKeeper_recordMotion(Cast *cast, s32 index, s32 clip, s32 start)
{
    s32 i;
    f32 length = castKeeper_playMotion(cast, index, clip, 1.0f);
    s32 count = (s32)(length * 60.0f);
    if (start + count >= 900)
        count = 900 - start;

    f32 time = 0.0f;
    for (i = start; i < start + count; i++) {
        TRACK(cast, index)->keys[i].x = castKeeper_getActorPosition(cast, index)[0];
        TRACK(cast, index)->keys[i].z = castKeeper_getActorPosition(cast, index)[2];
        TRACK(cast, index)->keys[i].dirX = castKeeper_getActorDirection(cast, index)[0];
        TRACK(cast, index)->keys[i].dirZ = castKeeper_getActorDirection(cast, index)[2];
        TRACK(cast, index)->keys[i].clip = clip;
        TRACK(cast, index)->keys[i].time = time;
        if (length <= time)
            time -= length;
        else
            time += 1.0f / 60.0f;
    }
    return start + count;
}
