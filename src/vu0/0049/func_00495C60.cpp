#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Vec4;
extern "C" u128 func_0044BD80(u128, s32, f32);

/* The pointer never changes, so each reference keeps its own stack slot. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)b); }
static inline u128 Sub(u128 a, const Vec4 &b)
{
    u128 value = b.q;
    return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)value, (Vec)value);
}
/* matching device: single clamp instructions, scheduled after the lane references are stored. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline u128 Scale(u128 a, f32 k) { return (u128)__builtin_mips5900_vmulf(15, (Vec)a, k, (Vec)a); }

static inline u128 Normalize(u128 a)
{
    Vec v = (Vec)a;
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    sum = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(
        __builtin_mips5900_vrsqrt(unit, 8, sum, 1)), sum);
    return (u128)sum;
}

/* Offsets inferred from the target selection and the time to each wall. */
struct Actor {
    u8 pad[0xF0];
    Vec4 position;
    Vec4 direction;
    u8 pad110[0x78];
    f32 speed;
    u8 pad18C[0x3184];
    Vec4 velocity;
    f32 remaining;
    u8 pad3324[0xC];
    Vec4 path[4];
};

extern "C" {
u128 func_00108830();
f32 func_001062DC(u128);

void func_00495C60(Actor *self)
{
    Vec4 target = { func_00108830() };
    target[1] = 0.0f;
    u128 delta = Sub(target.q, self->path[0]);
    f32 distance = func_001062DC(self->position.q);
    f32 scale = distance < 80.0f ? (distance - 20.0f) * 0.016666666f : 1.0f;
    Vec4 end = { Add(target.q, Scale(delta, scale)) };
    end[0] = Max(-105.0f, end[0]);
    end[0] = Min(105.0f, end[0]);
    end[2] = Max(-55.0f, end[2]);
    end[2] = Min(65.0f, end[2]);

    u128 dir = Normalize(Sub(end.q, self->position));
    self->path[1] = target;
    self->path[3] = end;
    self->direction.q = dir;
    self->velocity.q = Scale(dir, self->speed);

    f32 gap;
    f32 time = 2000.0f;
    /* Time until the first wall along X and along Z. */
    if (self->velocity[0] < -0.1f)
        {
        gap = (-115.0f - self->position[0] + 10.0f) / self->velocity[0];
        time = gap <? time;
    }
    else if (self->velocity[0] > 0.1f)
        {
        gap = (115.0f - self->position[0] - 10.0f) / self->velocity[0];
        time = gap <? time;
    }
    if (self->velocity[2] < -0.1f)
        {
        gap = (-65.0f - self->position[2] + 10.0f) / self->velocity[2];
        time = gap <? time;
    }
    else if (self->velocity[2] > 0.1f)
        {
        gap = (75.0f - self->position[2] - 10.0f) / self->velocity[2];
        time = gap <? time;
    }
    self->remaining = time;
}
}
