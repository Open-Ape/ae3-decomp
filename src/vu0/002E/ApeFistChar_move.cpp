#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for VU0 math. */
typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    /* matching device: retain the EE shift latency and extract the low float word. */
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Model {
    u8 pad0[0x100];
    f32 time;
};

struct Motion {
    u8 pad0[0x30];
    f32 start;
    u8 pad34[0xC];
    Vec4 initial, acceleration, limit;
    f32 end;
    u8 pad74[0xC];
    Vec4 braking;
};

struct Arena {
    u8 pad0[0x70];
    f32 limit;
};

struct Actor {
    u8 pad0[0x23C];
    f32 facing;
    u8 pad240[8];
    f32 guard, speed;
    Model *model;
    f32 duration;
    u8 pad258[8];
    Vec4 position;
    u8 pad270[0x10];
    Vec4 velocity;
    Actor *other;
    u8 pad294[8];
    f32 rate;
    u8 pad2A0[0x20];
    Arena *arena;
    u8 pad2C4[0x2D14 - 0x2C4];
    f32 recoil, direction;
    u8 pad2D1C[4];
    s32 phase;
    Motion *motion;
};

extern "C" {
extern f32 game_pictureRate;
f32 ApeFistChar_getOpponentDistance(Actor *);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
}

inline void ElemRef::operator=(f32 value) const
{
    p->q = simd_Vector_with(p->q, i, value);
}

/* Replace one component of a packed vector with a 32-bit value. */
static inline u128 set_lane(u128 v, s32 i, s32 value)
{
    v2di mask, bits;
    /* matching device: reuse t5 for the rotation count. */
    register s32 sh asm("t5") = 16 - i * 4;

    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: only the low 32 bits of the value are defined. */
    asm("pand %0,%1,%2" : "=&r"(bits) : "r"(value), "r"(mask));
    /* matching device: rotate value and mask into lane i */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

static inline void copyLimit(const ElemRef &dst, const ElemRef &src)
{
    union { f32 f; s32 i; } value;
    value.f = simd_Vector_get(src.p->q, src.i);
    dst.p->q = set_lane(dst.p->q, dst.i, value.i);
}

static inline void apply(Actor *self, Vec4 acceleration)
{
    v4sf a = (v4sf)acceleration.q;
    v4sf v = (v4sf)self->velocity.q;
    a = __builtin_mips5900_vmulf(15, a, self->speed, a);
    a = __builtin_mips5900_vmulf(15, a, self->rate, a);
#ifndef VERSION_SCPS_15096
    a = __builtin_mips5900_vmulf(15, a, 59.94f / game_pictureRate, a);
#endif
    self->velocity.q = (u128)__builtin_mips5900_vadd(15, v, a, v);
}

/* Separate comparisons preserve the order of the two lane references. */
static inline bool less(f32 a, f32 b)
{
    return a < b;
}

static inline bool greater(f32 a, f32 b)
{
    return a > b;
}

/* Moves the fighter in each picture as its motion asks, keeps it 5 to 42 units from the opponent and inside the arena,
 * and refills its guard within two seconds. */
extern "C" void ApeFistChar_move(Actor *self)
{
    switch (self->phase) {
    case 0:
        if (self->motion->start <= self->model->time / self->duration) {
            self->velocity = self->motion->initial;
            ++self->phase;
        }
        break;
    case 1:
        apply(self, self->motion->acceleration);
        for (s32 i = 0; i < 3; ++i) {
            if (self->motion->limit[i] < 0.0f) {
                if (less(self->velocity[i], self->motion->limit[i]))
                    copyLimit(self->velocity[i], self->motion->limit[i]);
            } else {
                if (greater(self->velocity[i], self->motion->limit[i])) {
                    const ElemRef &dst = self->velocity[i];
                    const ElemRef &src = self->motion->limit[i];
                    dst = simd_Vector_get(src.p->q, src.i);
                }
            }
        }
        if (self->motion->end <= self->model->time / self->duration)
            ++self->phase;
        break;
    case 2: {
        apply(self, self->motion->braking);
        s32 stopped = 1;
        for (s32 i = 0; i < 3; i += 2) {
            if (self->motion->braking[i] < 0.0f) {
                if (self->velocity[i] < 0.0f)
                    self->velocity[i] = 0.0f;
                else
                    stopped = 0;
            } else {
                if (self->velocity[i] > 0.0f)
                    self->velocity[i] = 0.0f;
                else
                    stopped = 0;
            }
        }
        if (self->position[1] == 0.0f)
            self->velocity[1] = 0.0f;
        else
            stopped = 0;
        if (stopped)
            ++self->phase;
        break;
    }
    }

#ifdef VERSION_SCPS_15096
    self->position[0] = self->position[0] + self->velocity[0] * self->direction *
                        (self->speed * self->facing) * self->rate;
#else
    self->position[0] = self->position[0] + self->velocity[0] * (59.94f / game_pictureRate) *
                        (self->rate * self->speed) * (self->facing * self->direction);
#endif
    if (ApeFistChar_getOpponentDistance(self) < 5.0f) {
        self->position[0] = self->other->position[0] - self->facing * 5.0f;
        self->direction = self->recoil;
    }
    if (ApeFistChar_getOpponentDistance(self) > 42.0f)
        self->position[0] = self->other->position[0] - self->facing * 42.0f;
    if (less(self->position[0], -self->arena->limit))
        self->position[0] = -self->arena->limit;
    if (less(self->arena->limit, self->position[0]))
        self->position[0] = self->arena->limit;

#ifdef VERSION_SCPS_15096
    self->position[1] = self->position[1] + self->velocity[1] * self->speed * self->rate;
#else
    self->position[1] = self->position[1] + self->velocity[1] * (59.94f / game_pictureRate) *
                        (self->rate * self->speed);
#endif
    if (self->position[1] < 0.0f)
        self->position[1] = 0.0f;
#ifdef VERSION_SCPS_15096
    self->position[2] = self->position[2] + self->velocity[2] * self->speed * self->rate;
#else
    self->position[2] = self->position[2] + self->velocity[2] * (59.94f / game_pictureRate) *
                        (self->rate * self->speed);
#endif
    f32 full = 1.0f;
    self->guard = full <? (self->guard + 1.0f / (game_pictureRate * 2.0f));
}
