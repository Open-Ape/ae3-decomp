/* Writes a straight walk between two points into the key track of one actor. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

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

    Point() {}
    Point(u128 v) : q(v) {}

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

/* The compiler converts between the two 128-bit modes only through a variable. */
static inline u128 bits(Vec v) { return (u128)v; }
static inline Vec vec(u128 v) { return (Vec)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline bool same(f32 a, f32 b) { return (s32)(a * 1000.0f) == (s32)(b * 1000.0f); }

/* matching device: the definition has three arguments and ignores the playback rate passed in f12. */
extern "C" f32 castKeeper_playMotion(Cast *, s32, s32, f32);

extern "C" void castKeeper_recordWalk(Cast *cast, s32 index, s32 first, s32 last, Point from, Point to, u128 facing)
{
    s32 step = 0;
    s32 clip;
    s32 moving;

    if (same(from[0], to[0]) & same(from[1], to[1]) & same(from[2], to[2])) {
        clip = 1;
        moving = 0;
    } else {
        clip = 2;
        moving = 1;
    }

    f32 length = castKeeper_playMotion(cast, index, clip, 1.0f);
    f32 time = 0.0f;
    for (s32 i = first; i <= last; i++, step++) {
        f32 ratio = (f32)step / ((f32)last - (f32)first);
        Point pos, dir;
        Vec start = vec(from.q);
        Vec end = vec(to.q);
        Vec path = sub(end, start);
        /* matching device: no code. It keeps the end point in its own vector register until the
           ratio is known; the start point is listed twice to rank it above the ratio when the
           registers are handed out. */
        asm("" : "+j"(ratio) : "j"(end), "j"(start), "j"(start));
        pos.q = bits(add(start, scale(path, ratio)));
        if (moving)
            dir.q = bits(normalized(path));
        else
            dir.q = facing;

        TRACK(cast, index)->keys[i].x = pos[0];
        TRACK(cast, index)->keys[i].z = pos[2];
        TRACK(cast, index)->keys[i].dirX = dir[0];
        TRACK(cast, index)->keys[i].dirZ = dir[2];
        TRACK(cast, index)->keys[i].clip = clip;
        TRACK(cast, index)->keys[i].time = time;
        if (length <= time)
            time -= length;
        else
            time += length * (1.0f / 60.0f);
    }
}
