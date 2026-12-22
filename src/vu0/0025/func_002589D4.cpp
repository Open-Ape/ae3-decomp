// Panel tint: moves the four colour channels towards the end colour by one frame.
#include "common.h"

typedef int v2di __attribute__((mode(V2DI)));

struct Vec4;
extern "C" {
f32 func_0044BD5C(u128 v, s32 lane);             /* reads one lane */
u128 func_0044BD80(u128 v, s32 lane, f32 value); /* returns v with one lane replaced */
}

/* Proxy for one float of a vector. Get and Put work in place, Read and Write call the shared helpers. */
struct Lane {
    Vec4 *const v;
    const s32 i;
    Lane(Vec4 *p, s32 n) : v(p), i(n) {}
    f32 Get() const;
    f32 Read() const;
    void Put(f32 f) const;
    void Write(f32 f) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline f32 Lane::Get() const
{
    u128 t;
    f32 f;
    /* matching device: the variable shift has no C form; the nops are part of the retail sequence. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v->q));
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::Put(f32 value) const
{
    u128 old = v->q;
    u128 mask = 0xFFFFFFFF;
    v2di word;

    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "0"(value), "r"(mask));
    /* matching device: rotate the word and the mask into the same lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
    v2di keep = __builtin_mips5900_pnor((v2di)mask, (v2di)(u128)0);
    v->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, keep), word);
}

inline f32 Lane::Read() const { return func_0044BD5C(v->q, i); }
/* matching device: reading the index into a local first keeps the two call tails apart until they are scheduled. */
inline void Lane::Write(f32 value) const
{
    s32 n = i;
    v->q = func_0044BD80(v->q, n, value);
}

struct Panel {
    u8 pad0[0x74];
    u32 tint[4];         /* 74: RGBA bytes, one per corner */
    u8 pad84[0x9C];
    Vec4 color;          /* 120: tint as floats */
    Vec4 fade;           /* 130: colour change per frame */
};

/* Returns true once every channel has reached its end value. */
extern "C" bool func_002589D4(Panel *p, Vec4 look)
{
    bool done = true;
    u32 tint = 0;

    for (s32 i = 0; i < 4; i++) {
        if (p->color[i].Get() != look[i].Get()) {
            if (p->color[i].Get() > look[i].Get()) {
                p->color[i].Put(p->color[i].Get() - p->fade[i].Get());
                if (p->color[i].Get() <= look[i].Get())
                    p->color[i].Write(look[i].Read());
                else
                    done = false;
            } else {
                p->color[i].Write(p->color[i].Get() + p->fade[i].Get());
                if (p->color[i].Get() >= look[i].Get())
                    p->color[i].Write(look[i].Read());
                else
                    done = false;
            }
        }
        tint |= (u32)p->color[i].Get() << (i * 8);
    }
    p->tint[3] = p->tint[2] = p->tint[1] = p->tint[0] = tint;
    return done;
}
