/* matching device: -mvu0-use-vf1-vf31 for the vector builtins. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Matrix { s128 x, y, z, w; };
struct Speed {
    f32 f0, f4;
    u8 pad8[8];
    s128 v10, v20, v30;
    f32 f40, f44;
    u8 pad48[4];
    f32 f4C, f50, f54;
};
struct Body {
    u8 pad0[0x10];
    Speed push;
    u8 pad70[0xE0 - 0x70];
    s128 facing;
    u8 padF0[0x200 - 0xF0];
    Speed speed;
    u8 pad260[0x3D0 - 0x260];
    u8 sound[0x834 - 0x3D0];
    f32 delay;
};
struct Swing { f32 reach, angle; };
struct State { void *handler; s32 arg; };
struct Action {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[8];
    State next;
    u8 pad34[4];
    Swing *swing;
    u8 pad3C[4];
    s32 kind;
    f32 slide;
    u8 pad48[4];
    s32 soundTimer;
};

extern "C" {
extern f32 game_pictureTime;
extern const State PlayerClimb_Step_BeginHold, PlayerClimb_Step_BeginClimbUp, D_00710F48;
/* matching device: the matched definition returns a pointer. It is returned as s32 here. */
s32 PlayerJump_create(Body *, s32, f32, f32);
s32 PlayerBody_hasInput(Body *, s32);
s128 PlayerBody_getLeft(Body *);
void PlayerEffects_playGrab(void *, s32);
s32 PlayerState_updateAll(Action *);
/* matching device: the matched definition does not take the last argument, which is still passed here. */
void Heading_turnTo(s128 *, s128, f32);
Vec BarPart_moveTo(Swing *, f32, f32);
void BarPart_getMatrix(Matrix *, Swing *);
f32 simd_getY(s128);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 multiplyMatrixVector(const Matrix *, s128);
s128 Vector_withHeight(s128, f32);
}

/* matching device: one-instruction abs.s, which keeps the limit load ahead of the compare. */
static inline f32 fabs1(f32 v) { f32 r; __asm__("abs.s %0,%1" : "=f"(r) : "f"(v)); return r; }

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: read the low word as a float. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

static inline f32 reduce(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate in the FPU. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

/* matching device: one-instruction min.s, which stays out of the branch delay slot. */
static inline f32 min1(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

/* Wraps an angle to [-pi, pi]. */
static inline f32 wrap(f32 angle, f32 period)
{
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, period) + 3.1415927f;
    return reduce(angle + 3.1415927f, period) - 3.1415927f;
}

static inline void turn(f32 &angle, f32 by, f32 period) { angle = wrap(angle - by, period); }

static inline s32 change(Action *self, const State &next)
{
    self->next.handler = next.handler;
    self->next.arg = next.arg;
    return PlayerState_updateAll(self);
}

static inline void place(Action *self)
{
    Matrix m;
    Body *body = self->body;
    BarPart_moveTo(self->swing, self->swing->reach, self->swing->angle);
    BarPart_getMatrix(&m, self->swing);
    Heading_turnTo(&body->facing, multiplyMatrixVector(&m, simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f)), 31.415922f);
    s128 position = m.w;
    body->push.v20 = body->push.v30 = body->push.v10 = Vector_withHeight(position, 0.0f);
    body->push.f0 = body->push.f4 = 0.0f;
    f32 height = simd_getY(position);
    body->push.f50 = body->push.f54 = body->push.f4C = height;
    body->push.f40 = body->push.f44 = 0.0f;
}

static inline s32 jump(Action *self)
{
    Body *body = self->body;
    s128 back = (s128)__builtin_mips5900_vmulf(15, (Vec)body->facing, -0.3f, (Vec)body->facing);
    body->delay = 0.25f;
    body->speed.v20 = body->speed.v30 = body->speed.v10 = Vector_withHeight(back, 0.0f);
    body->speed.f0 = body->speed.f4 = 0.0f;
    PlayerEffects_playGrab(body->sound, 7);
    return PlayerJump_create(body, 2, 1.0f, 0.0f);
}

/* Swing state update. Sideways input turns the swing, forward input changes the slide speed, and query 8
 * leaves the state. The sign of the forward input selects the next state. */
extern "C" s32 PlayerClimb_move(Action *self)
{
    Body *body = self->body;
    f32 x = getX(PlayerBody_getLeft(body));
    if (fabs1(x) > 0.5f) {
        f32 tau = 6.2831855f;
        turn(self->swing->angle, x * -tau * game_pictureTime, tau);
    }
    place(self);
    if (PlayerBody_hasInput(body, 8))
        return jump(self);
    f32 z = getZ(PlayerBody_getLeft(body));
    if (fabs1(z) < 0.5f)
        self->slide = self->slide * 0.95f;
    else
        self->slide = min1((self->slide + z * game_pictureTime * -120.0f) >? -1.0f, 1.0f);
    if (--self->soundTimer == 0)
        PlayerEffects_playGrab(body->sound, 7);
    s32 kind = self->kind;
    if (kind != 0 && z == 0.0f)
        return change(self, PlayerClimb_Step_BeginHold);
    if (kind != 1 && z < 0.0f)
        return change(self, PlayerClimb_Step_BeginClimbUp);
    if (kind != 2 && z > 0.0f)
        return change(self, D_00710F48);
    return 0;
}
