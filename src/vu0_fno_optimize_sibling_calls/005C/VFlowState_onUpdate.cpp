/* matching device: -mvu0-use-vf1-vf31 enables the vector operations and -fno-optimize-sibling-calls keeps the
   last call returning here. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct Actor;
struct Effect {
    u8 pad0[0x10];
    f32 rate;
    u8 pad14[0x30 - 0x14];
    Vec pos;
};

/* Field names are inferred from the homing, contact and lifetime tests. */
struct Bullet {
    u8 pad0[8];
    u8 *target;
    u8 padC[0x140 - 0xC];
    Vec third;
    u8 pad150[0x1B0 - 0x150];
    Vec second;
    u8 pad1C0[0x220 - 0x1C0];
    Vec first;
    u8 pad230[0x290 - 0x230];
    Vec pos;
    u8 pad2A0[0x300 - 0x2A0];
    s32 effect;
    s32 frame;
};
struct VFlowState {
    u8 pad0[0x10];
    f32 rate;
    Bullet *owner;
    u8 pad18[0x40 - 0x18];
    s32 stage;
    f32 speed;
    f32 blend;
    u8 pad4C[0x60 - 0x4C];
    u8 homing;
    u8 pad61[0x70 - 0x61];
    Vec velocity;
    f32 timer;
    s32 frames;
};

extern "C" {
Vec *func_0037FEF8(u8 *);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
s32 func_001651E4(s32 *);
void func_0016525C(s32 *, s32);
Effect *func_001652F0(s32 *);
Effect *func_001652A8(s32 *);
void func_00378BD4(Bullet *);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec dot(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normal(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 length2(Vec v)
{
    f32 x;
    /* matching device: read the low word of the squared length. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(dot(v, v)));
    return x;
}

static inline f32 clamp(f32 v, f32 lo, f32 hi)
{
    /* matching device: max.s and min.s as separate helpers load each bound just before its use. */
    __asm__("max.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(lo));
    __asm__("min.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(hi));
    /* matching device: the extra use keeps the value in the first float register. */
    __asm__("" : "+f"(v));
    return v;
}

static inline Vec setW(Vec v, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(zw), (s128)v);
}

static inline bool passed(f32 done, f32 whole)
{
    bool r = true;
    if (!(done > whole))
        r = false;
    return r;
}

extern "C" void VFlowState_onUpdate(VFlowState *self)
{
    Vec to, from;

    self->frames++;
    self->blend = clamp(self->blend + 0.02f, 0.0f, 1.0f);
    switch (self->stage) {
    case 0:
        from = self->owner->third;
        to = self->owner->second;
        break;
    case 1:
        from = self->owner->second;
        to = self->owner->first;
        break;
    }
    Vec step = __builtin_mips5900_vmulf(15, normal(sub(to, from)), self->speed, to);
    if (self->owner->target[0x44D]) {
        Vec aim = add(*func_0037FEF8(self->owner->target + 0x390), self->owner->pos);
        f32 range = __builtin_sqrtf(length2(sub(*(Vec *)(self->owner->target + 0x450), aim)));
        if (range < 40.0f)
            self->homing = 1;
    }
    if (self->homing) {
        step = self->velocity;
        Timer_advance(&self->timer, 1.0f);
        if (Timer_get(&self->timer) > 0.0f) {
            if (func_001651E4(&self->owner->effect))
                func_0016525C(&self->owner->effect, 3);
            func_00378BD4(self->owner);
        }
    }
    Bullet *owner = self->owner;
    if (owner->frame >= 8) {
        owner->pos = add(owner->pos, step);
        /* matching device: the frame is read again after the move. */
        __asm__("" : "=m"(owner->frame));
    }
    if (owner->frame < 57) {
        func_001652F0(&owner->effect)->rate = self->rate;
        Effect *effect = func_001652A8(&self->owner->effect);
        effect->pos = setW(add(*func_0037FEF8(self->owner->target + 0x390), self->owner->pos), 1.0f);
    }
    /* matching device: move the start point to the VU before the end point. */
    __asm__("" : "+r"(to) : "j"(from));
    owner = self->owner;
    if (passed(length2(sub(owner->pos, from)), length2(sub(to, from)))) {
        if (++self->stage >= 2)
            func_00378BD4(owner);
    }
}
