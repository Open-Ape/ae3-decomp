/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    f32 get() const;
    void operator=(f32 f) const;
    void operator=(const ElemRef &o) const { *this = o.get(); }
    bool operator>(const ElemRef &o) const { return f32(*this) > f32(o); }
    bool operator<(const ElemRef &o) const { return f32(*this) < f32(o); }
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 v) : q(v) {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

/* matching device: extract the selected word after the three shift-register delay slots. */
inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" {
extern f32 D_00635488;
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
}

inline f32 ElemRef::get() const { return func_0044BD5C(p->q, i); }
inline void ElemRef::operator=(f32 f) const { p->q = func_0044BD80(p->q, i, f); }

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, (v4sf)a.q);
    return Vec4((u128)o);
}
static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, (v4sf)a.q);
    return Vec4((u128)o);
}

static inline f32 low(const u128 &v)
{
    f32 f;
    /* matching device: transfer the low word of the vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 truncate(f32 x)
{
    f32 whole;
    /* matching device: keep the truncated value in a floating-point register. */
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    return whole;
}

static inline f32 remainder(f32 x, f32 period)
{
    return x - truncate(x / period) * period;
}

/* Brings an angle back into -pi..pi. */
static inline f32 wrapAngle(f32 x)
{
    return x < 0.0f ? remainder(x - 3.14159274f, 6.28318548f) + 3.14159274f
                    : remainder(x + 3.14159274f, 6.28318548f) - 3.14159274f;
}

struct Source {
    u8 pad[0x90];
    Vec4 value;
};

struct State {
    u8 pad[0x60];
    Vec4 target, speed, value;
    u8 gap[0x50];
    u8 clamped, angular, limited, wrapped;
    Source *source;

};

extern "C" {
void func_0037AE9C(Source *);
void func_00389CF0(State *);
void func_00389BEC(State *);
void func_00389D9C(State *);
void func_00389EE4(State *, f32, f32);

/* Advances the value, stops it at the target or wraps its angles, then reports the change. */
void func_0038A084(State *self)
{
    u128 old = self->value.q;
    if (self->source) {
        func_0037AE9C(self->source);
        self->value.q = self->source->value.q;
    } else {
        self->value = old + self->speed * D_00635488;
    }
    if (self->clamped) {
        for (u32 i = 0; i < 4; ++i) {
            if (self->speed[i] > 0.0f) {
                if (self->value[i] > self->target[i]) {
                    self->value[i] = self->target[i];
                    self->speed[i] = 0.0f;
                }
            } else if (self->speed[i] < 0.0f) {
                if (self->value[i] < self->target[i]) {
                    self->value[i] = self->target[i];
                    self->speed[i] = 0.0f;
                }
            }
        }
    }
    if (self->angular) {
        for (u32 i = 0; i < 4; ++i)
            self->value[i] = wrapAngle(self->value[i]);
    }
    func_00389CF0(self);
    func_00389BEC(self);
    func_00389D9C(self);
    func_00389EE4(self, low(old), low(self->value.q));
}
}
