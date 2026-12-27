#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Hit {
    Vec point;
    u8 pad10[0x1C];
    u8 hit;
};

/* The layouts are inferred from the distance and climb calculations. */
struct Path {
    f32 fraction;
    u8 pad4[12];
    Vec start;
    Vec end;
};

struct Actor {
    u8 pad0[0x20];
    Vec position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    Vec facing;
    u8 padF0[0x2E0];
    u8 voice[4];
};

struct Climb {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[0x14];
    Path *path;
    u8 leaving;
    u8 pad3D[0xB];
    s32 voiceDelay;
};

extern "C" {
Vec PlayerBody_getLeft(Actor *);
s32 PlayerClimb_moveAlongBar(Climb *, f32);
void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);
f32 Vector_dot(Vec, Vec);
s32 PlayerHanging_create(Actor *, Vec, s32);
void PlayerEffects_playSound(void *, const char *);
s32 player_getCharacter(void);
s32 PlayerClimb_move(Climb *);
extern f32 game_pictureRate;
extern const char D_00710FE0[];
}

static inline f32 GetZ(Vec v)
{
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0);
    f32 z;
    /* matching device: read the low word of the upper half. */
    asm("sll %0,%1,0" : "=r"(z) : "r"(high));
    return z;
}

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack four floats as two pairs of lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Climbs at up to 20 units per second with an overhead collision check and switches to hanging when pressing upward
 * within 15 units of the top. */
extern "C" s32 PlayerClimb_climbUp(Climb *self)
{
    Actor *actor = self->actor;
    f32 zero = 0.0f;
    f32 reach = 20.0f;
    f32 speed = GetZ(PlayerBody_getLeft(actor));
    f32 fraction = self->path->fraction;
    PlayerClimb_moveAlongBar(self, reach);

    Vec from = WithY(actor->position, actor->height);
    Vec to = __builtin_mips5900_vadd(15, from, Pack(zero, reach, zero, zero), from);
    Hit result;
    LineHit_construct(&result, from, to, 0, 0, 0);
    if (result.hit)
        self->path->fraction = fraction;

    Path *path = self->path;
    f32 left = 1.0f - path->fraction;
    Vec d = __builtin_mips5900_vsub(15, path->end, path->start, d);
    if (left * __builtin_sqrtf(Vector_dot(d, d)) <= 15.0f && speed < zero) {
        Vec back = __builtin_mips5900_vmulf(15, actor->facing, -1.5f, back);
        Vec target = __builtin_mips5900_vadd(15, self->path->end, back, target);
        self->leaving = 1;
        return PlayerHanging_create(actor, target, 1);
    }
    if (--self->voiceDelay == 0) {
        PlayerEffects_playSound(actor->voice, D_00710FE0);
        s32 frames = !player_getCharacter() ? 16 : 20;
        self->voiceDelay = (s32)((frames + 0.499999f) * game_pictureRate * 0.016666666f);
    }
    return PlayerClimb_move(self);
}
