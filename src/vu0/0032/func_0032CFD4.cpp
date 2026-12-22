/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 setW(u128 v, f32 w)
{
    Words hi;
    /* matching device: combine Z with the new W word. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (u128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

static inline f32 getY(u128 v)
{
    Words lane = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: take the low word of the rotated vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(lane));
    return y;
}

static inline Vec makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Hit {
    u128 point, normal;
    s32 fields[3];
    u8 hit;
};

struct Follower {
    u8 pad0[0x30];
    u128 ground;
    u8 pad40[0x30];
    f32 speed, speedTarget;
    u8 pad78[8];
    u128 position, positionStart, positionTarget;
    f32 riseSpeed, riseTarget;
    u8 padB8[4];
    f32 height, heightStart, heightTarget;
    u8 padC8[0x1D8];
    f32 fallSpeed, fallTarget;
    u8 pad2A8[4];
    f32 fall, fallStart, fallEnd;
    u8 pad2B8[0x128];
    u128 landing;
};

extern "C" {
u128 func_0047DACC(u128, f32);
f32 func_0044C3A8(u128);
void func_002903B8(Hit *, u128, u128, s32, s32, s32, f32);

/* Lands the follower on the ground below it, or lets it fall a little faster when there is none. */
void func_0032CFD4(Follower *self)
{
    Hit hit;
    f32 zero = 0.0f;
    u128 position = setY(self->position, self->height);
    Vec from = add((Vec)position, makeVec(zero, 14.0f, zero, zero));
    f32 limit = 4.0f;
    Vec to = add((Vec)position, makeVec(zero, 3.5f, zero, zero));
    func_002903B8(&hit, (u128)from, (u128)to, 0, 0, 0, limit);
    if (hit.hit) {
        if (self->fall <= zero) {
            u128 landing = setW(setY(position, getY(hit.point)), 1.0f);
            u128 flat = func_0047DACC(landing, zero);
            /* The order of these stores is the game's. */
            self->position = flat;
            self->positionTarget = flat;
            self->positionStart = flat;
            self->speedTarget = zero;
            self->speed = zero;
            f32 height = func_0044C3A8(landing);
            self->height = height;
            self->heightTarget = height;
            self->riseTarget = zero;
            self->riseSpeed = zero;
            self->ground = landing;
            self->fall = zero;
            self->fallEnd = zero;
            self->fallStart = zero;
            self->fallTarget = zero;
            self->heightStart = height;
            self->landing = landing;
            self->fallSpeed = zero;
        }
    } else {
        f32 fall = ((self->fall + -0.1f) >? -4.0f) <? limit;
        self->fall = fall;
        self->fallTarget = zero;
        self->fallEnd = fall;
        self->fallSpeed = zero;
        self->fallStart = fall;
    }
}
}
