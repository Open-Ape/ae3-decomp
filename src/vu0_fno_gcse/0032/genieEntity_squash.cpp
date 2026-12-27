#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: -fno-gcse; with the pass on, the function is 16 bytes too long. */
/* matching device: vf0 supplies the unit numerator and the up axis. */
register Vec unit asm("vf0");

namespace {
/* Layouts inferred from the tween stores and the name constructors. */
typedef f32 (*Curve)(f32);
struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};
struct AngleTween {
    f32 time, duration;
    Curve curve;
    s32 active;
    f32 value, from, to;
};
struct Params { f32 start, end, rate; };
struct Quads { s128 lo, hi; };
struct Name {
    /* matching device: written through a union member so the copy keeps the retail order. */
    union { s128 word[2]; char text[32]; };
    void set(const Quads &q) { word[0] = q.lo; word[1] = q.hi; }
};
struct Cue { Name name; Params params; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Owner {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
};
struct Link { s32 pad; Owner *owner; };
struct Enemy {
    u8 pad[0x64];
    Link *link;
    u8 pad68[0x18];
    s128 position;
    u8 pad90[0x2C];
    f32 height;
    u8 padC0[0x50];
    Tween rise;
    u8 pad128[0x18];
    Vec facing;
    u8 pad150[0x70];
    AngleTween lean, turn;
    u8 pad1F8[0x48];
    Tween scale;
    u8 pad258[0x154];
    s32 state;
    u8 pad3B0[8];
    s32 elapsed;
    u8 pad3BC[0x4C];
    s32 immune;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the second word without converting the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline f32 dot(Vec a, Vec b)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(dot3(a, b)));
    return x;
}

static inline Vec normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    sq = __builtin_mips5900_vmulf(15, v, inverse, v);
    return sq;
}

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

extern "C" {
extern const char D_0070C690[], D_0070C660[];
extern const Quads D_0070C960;
extern f32 game_pictureRate;
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
void MotionPart_constructBetweenFrames(Params *, f32, f32, f32);
Node *MotionPlayer_queueMotion(void *, Cue *, s32, f32);
void genieEntity_turnToPlayer(Enemy *, f32);
s128 Vector_withHeight(s128, f32);
s32 sound_play(const Name &);
f32 easeBump(f32);
/* matching device: the matched definitions declare these pointers as s32 and return a value. */
void playerMotion_make(Cue *, const char *, Params *);
void playerMotion_makeWhole(Cue *, const char *);
/* matching device: the matched definition returns nothing; this call uses the value left in v0. */
void *genieEntity_getMotionLayer(Enemy *);

s32 genieEntity_squash(Enemy *self, f32 strength)
{
    Cue first;
    Params params;
    Cue second;
    Name name;
    self->elapsed = 0;
    s32 state = self->state;
    if (state == 0 || state == 2)
        return 0;
    f32 one = 1.0f;
    bool strong = strength > one;
    if (!strong && self->immune > 0)
        return 0;

    if (state == 1) {
        MotionPart_constructBetweenFrames(&params, -0.25f, 31.0f, 32.0f);
        playerMotion_make(&first, D_0070C690, &params);
        playerMotion_makeWhole(&second, D_0070C660);
        Node *node = MotionPlayer_queueMotion(genieEntity_getMotionLayer(self), &first, 8, one);
        node->part->enabled = 1;
        MotionPlayer_queueMotion(node, &second, 18, one);
    }

    f32 zero = 0.0f;
    f32 grow = strength * 0.05f;
    f32 lift = strength * 0.04f;
    f32 height = strength * -2.0f;
    f32 growTime = grow + 0.15f;
    f32 liftTime = lift + 0.08f;
    f32 size = 0.9f - grow;
    self->scale.from = self->scale.value = one;
    self->scale.time = zero;
    self->scale.duration = growTime;
    self->scale.time = least(zero, growTime);
    self->scale.to = size;
    self->scale.curve = easeBump;
    self->rise.from = self->rise.value = zero;
    self->rise.time = zero;
    self->rise.to = height;
    self->rise.duration = liftTime;
    self->rise.time = least(zero, liftTime);
    self->rise.curve = easeBump;
    genieEntity_turnToPlayer(self, 1.04719734f);

    f32 ownHeight = self->height;
    Owner *owner = self->link->owner;
    s128 target = setY(owner->position, owner->height);
    Vec origin = (Vec)Vector_withHeight(self->position, ownHeight);
    Vec gap = __builtin_mips5900_vsub(15, (Vec)target, origin, origin);
    Vec toward = normalize((Vec)setY((s128)gap, zero));
    Vec facing = self->facing;
    Vec up;
    /* Up axis: zero the X, Z and W lanes, then take Y from the unit lane. */
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    Vec side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(facing, up), up, facing);
    f32 lean = dot(toward, facing) * -0.34906581f;
    f32 turn = dot(toward, side) * 0.34906581f;
    self->lean.time = zero;
    self->lean.duration = 0.5f;
    self->lean.from = self->lean.value;
    self->lean.to = lean;
    self->lean.time = least(zero, 0.5f);
    self->lean.curve = easeBump;
    self->turn.time = zero;
    self->turn.duration = 0.4f;
    self->turn.from = self->turn.value;
    self->turn.to = turn;
    self->turn.time = least(zero, 0.4f);
    self->turn.curve = easeBump;
    name.set(D_0070C960);
    sound_play(name);
    self->immune = (s32)(game_pictureRate * 30.499998f * 0.016666666f);
    return 1;
}
}
