#include "m2c_ee_packed.h"
/* matching device: -fforce-addr preserves the position and radius load order. */

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the update and movement checks. */
struct Effect {
    u8 pad00[0x24];
    void *owner;
    u32 pad28;
    u32 mode, nextMode;
    s32 handle, active;
    u8 query[0x14], sound[0x40];
    s32 delay, life, steps;
    Vec position, velocity;
    u8 padC0[0x10];
    f32 phase, rate;
    u32 padD8;
    u8 hit, tested;
    u8 padDE[2], matrix[0x40];
    u32 pad120;
    f32 height;
    u8 pad128, attached, pad12A, timed, visible, animating;
    s32 frame;
    f32 elapsed;
    s128 scale;
    f32 boost, timer, remaining, radius;
    u32 pad160;
    f32 opacity;
    u32 ticks;
    f32 changeTime;
};

extern "C" {
extern f32 D_00635488;
extern u8 D_006478CC, D_00647810;
extern void *D_0064943C;
s32 func_002799C4(void *, s128);
void func_002801EC(void *, s32);
void func_004D3474(Effect *, u32);
void func_002464B0(void *, void *, f32, f32);
void func_002464D0(void *);
s32 func_00254304(void *, s128, f32 *);
void func_004D4F2C(Effect *);
s32 func_00286EEC(s128, void *, f32 *, f32);
}

static inline f32 fractional(f32 x)
{
    f32 whole;
    /* matching device: truncate in the FPU without a general register transfer. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    /* matching device: keep the phase in f1 through the in-place subtraction. */
    register f32 r asm("$f1") = x;
    asm("sub.s %0,%0,%1" : "+f"(r) : "f"(whole));
    return r;
}

/* matching device: pack the two scale axes with fixed Z and W lanes. */
static inline s128 scale(f32 x, f32 y)
{
    return m2c_ee_vec4_bits(x, y, 1.0f, 0.0f);
}

static inline s128 probe(s128 p)
{
    /* matching device: insert the probe radius in the high word. */
    s128 pair = m2c_ee_ppacw_bits(10.0f, p);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), p);
}

extern "C" s32 func_004D46F8(Effect *self)
{
    if (--self->delay > 0)
        return 1;

    f32 dt = D_00635488;
    --self->life;
    self->timer -= dt;
    if (self->timer < 0.0f)
        self->timer = 0.0f;
    f32 phase = self->phase + (self->rate + self->boost) * dt;
    self->phase = fractional(phase);

    if (self->steps > 0) {
        if (--self->steps == 0)
            return 0;
        self->position = __builtin_mips5900_vadd(15, self->position, self->velocity, self->position);
        return 1;
    }

    self->active = func_002799C4(self->query, (s128)self->position);
    if (self->timed && D_006478CC) {
        self->remaining -= dt;
        if (self->remaining < 0.0f)
            return 0;
    }
    if (self->mode != self->nextMode && D_006478CC) {
        self->changeTime -= dt;
        if (self->changeTime < 0.0f) {
            if (self->handle)
                func_002801EC(self->owner, self->handle);
            self->mode = self->nextMode;
            func_004D3474(self, self->mode);
        }
    }
    if (self->animating) {
        s32 normal = self->mode <= 2;
        if ((u8)normal) {
            s128 frames[8];
            frames[0] = scale(1.0f, 1.0f);
            frames[1] = scale(0.6f, 1.5f);
            frames[2] = scale(0.2f, 2.0f);
            frames[3] = scale(0.8f, 1.5f);
            frames[4] = scale(1.6f, 1.0f);
            frames[5] = scale(2.0f, 0.6f);
            frames[6] = scale(1.5f, 0.8f);
            frames[7] = scale(1.0f, 1.0f);
            self->scale = frames[self->frame++];
            if (self->frame >= 8)
                self->animating = 0;
        }
        s32 spinning = self->mode - 10 < 2;
        if ((u8)spinning) {
            if (self->elapsed == 0.0f)
                self->boost = 0.0f;
            else if (self->elapsed < 0.1f)
                self->boost += dt * 40.0f;
            if (self->elapsed >= 0.5f) {
                self->boost -= dt * 8.0f;
                if (self->boost <= 0.0f) {
                    self->boost = 0.0f;
                    self->animating = 0;
                }
            }
            self->elapsed += dt;
        }
    }
    ++self->ticks;
    s32 mask = self->timed ? 63 : 127;
    if (!(self->ticks & mask))
        func_002464B0(self->sound, &D_00647810, 1.0f, 1.0f);
    func_002464D0(self->sound);
    if (!self->active) {
        self->visible = 0;
        return 1;
    }

    f32 distance;
    s32 found = func_00254304(D_0064943C, probe((s128)self->position), &distance);
    self->visible = 1;
    if (!found || distance >= 500.0f)
        self->visible = 0;
    else if (distance >= 400.0f) {
        self->visible = 1;
        self->opacity = 1.0f - (distance - 400.0f) * 0.01f;
    } else {
        self->visible = 1;
        self->opacity = 1.0f;
    }
    if (self->timed && self->attached)
        func_004D4F2C(self);
    if (!self->attached && !self->tested) {
        self->hit = func_00286EEC((s128)self->position, self->matrix, &self->height, 30.0f);
        self->tested = 1;
    }
    return 1;
}
