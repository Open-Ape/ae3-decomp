/* Draw the control polygon and join consecutive samples of the curve.
 * Restore the parameter and clear the cached-point flag after drawing. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The first draw initializes the shared context through func_002478EC (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the component pair in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the component pair in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec {
    v4si v;
    Vec() {}
};

struct Curve;
extern "C" {
v4si func_0036F83C(Curve *) throw();
void func_00247A9C(DbgDraw *, v4si, v4si, v4si, v4si) throw();
}

struct Curve {
    v4si p[4];
    u8 pad40[0x40];
    v4si cached;
    u8 pad90[0x14];
    f32 t;
    s32 valid;
    s32 closed;
    static u8 Bit(s32 x)
    {
        s32 v = x & 1;
        __asm__("" : "+r"(v)); /* matching device: opaque bool */
        return v;
    }
    u8 HasPoint() const { return Bit(valid); }
    u8 Closed() const { return Bit(closed); }
    v4si Point()
    {
        if (HasPoint())
            return cached;
        return func_0036F83C(this);
    }
    bool Advance()
    {
        valid = 0;
        t += 0.1f;
        if (t >= 1.0f) {
            t = 1.0f;
            return true;
        }
        return false;
    }
};

static inline void Line(DbgDraw &d, const v4si &a, const v4si &b, v4si color)
{
    v4si to = b;
    v4si from = a;
    func_00247A9C(&d, from, color, to, color);
}

extern "C" void func_0036FC28(Curve *c)
{
    f32 limitValue = 1.0f;
    v4si red = Vec4(limitValue, 0.0f, 0.0f, 1.0f);
    v4si green = Vec4(0.0f, 1.0f, 0.0f, 1.0f);
    DbgDraw &d = GetD_0072C6E0();
    Line(d, c->p[0], c->p[1], red);
    Line(d, c->p[1], c->p[2], red);
    if (c->Closed())
        Line(d, c->p[2], c->p[3], red);
    f32 saved = c->t;
    Vec pt[2];
    pt[0].v = c->Point();
    while (!c->Advance()) {
        /* matching device: reload the previous sample in t7 before testing the cache flag. */
        asm("" : "+m"(pt[0]));
        register v4si prev asm("t7") = pt[0].v;
        asm("" : "+r"(prev));
        pt[1].v = prev;
        /* matching device: test the low bit in t6 with the byte conversion intact. */
        register s32 cached asm("t6") = c->valid & 1;
        asm("" : "+r"(cached));
        pt[0].v = (u8)cached ? c->cached : func_0036F83C(c);
        Line(d, pt[0].v, pt[1].v, green);
    }
    c->t = saved;
    c->valid = 0;
}
