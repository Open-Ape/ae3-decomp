#include "common.h"

namespace EmitterSpawn {

struct Curve;
struct State;

extern "C" {
extern s32 D_0063D580;
f32 func_0049DAC0(Curve *, f32, f32, f32);
s32 func_00162A74(State *, s32);
}

/* The Japanese version has no generator of its own for the effects: it draws from the shared one. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern u8 D_00698E48[];
f32 func_0036F4D4(void *);
}
static inline f32 randomUnit() { return func_0036F4D4(D_00698E48); }
#else
extern "C" f32 func_00168DAC();
static inline f32 randomUnit() { return func_00168DAC(); }
#endif

/* Curve and span layouts follow the initialization in func_00162198. */
struct Curve {
    f32 (*fn)(f32);
    u8 reverse, invert, relative, pad;

    f32 eval(f32 t, f32 base, f32 delta)
    {
        if (reverse)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 k;
        if (invert)
            k = 1.0f - v;
        else
            k = v;
        return base + delta * k;
    }
};

struct Span {
    f32 base, upper, delta, deltaMax;
    Curve *curve;

    f32 sample(f32 t, f32 lo)
    {
        f32 hi = func_0049DAC0(curve, t, upper, deltaMax);
        return lo + (hi - lo) * randomUnit();
    }
};

struct Source {
    u8 pad[0x3C];
    f32 duration;
    u8 pad40[0x330];
    f32 fullRate;
};
struct Owner {
    u8 pad[0x130];
    f32 level;
};

/* matching device: min.s and max.s as one-instruction helpers, which leave the branch slot after them empty. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 clamp(f32 x, f32 lo, f32 hi)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(x), "f"(lo));
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(r), "f"(hi));
    return r;
}
/* matching device: the round trip stays in a floating-point register. Two statements give the reload of the
   pending count its place before the integer conversion. */
static inline f32 truncate(f32 x)
{
    asm("cvt.w.s %0,%0" : "+f"(x));
    asm("cvt.s.w %0,%0" : "+f"(x));
    return x;
}
/* The sum is written through the address taken before the samples are drawn. */
static inline void add(f32 &total, f32 amount) { total += amount; }

struct State {
    void *vt;
    Source *source;
    Owner *owner;
    s32 w0C;
    f32 elapsed;
    void *list;
    f32 pending, next;
    Span span[5];

    f32 ratio()
    {
        if (source->duration == 0.0f)
            return 0.0f;
        return elapsed / source->duration;
    }
    f32 sample(s32 i, f32 t)
    {
        return span[i].sample(t, span[i].curve->eval(t, span[i].base, span[i].delta));
    }
};

/* Below the full rate the count falls in proportion to the owner's level. */
static inline f32 rateScale(Owner *owner, Source *source)
{
    f32 level = owner->level;
    if (source->fullRate != 0.0f && level < 1.0f)
        return minimum(level / source->fullRate, 1.0f);
    return 1.0f;
}

extern "C" void func_00163280(State *self)
{
    f32 t = clamp(self->ratio(), 0.0f, 1.0f);
    s32 count = 0;
    if (self->elapsed >= self->next) {
        f32 scale = rateScale(self->owner, self->source);
        add(self->pending, self->sample(1, t) * scale);
        count = (s32)truncate(self->pending);
        self->pending -= (f32)count;
        add(self->next, self->sample(2, t));
    }
    if (count)
        D_0063D580 += func_00162A74(self, count);
}

} // namespace EmitterSpawn
