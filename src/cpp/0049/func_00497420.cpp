#include "common.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &n) { lo = n.lo; hi = n.hi; }
    Name &operator=(const Name &n) { lo = n.lo; hi = n.hi; return *this; }
};

/* Inferred from the default values: six empty names, two vectors and the scalar settings. */
struct Settings {
    Name first, second, third, fourth, fifth;
    f32 rate, limit;
    u8 enabled;
    s128 offset, target;
    f32 blend;
    Name sixth;
    u8 active;
    f32 near, middle, far, elapsed;
    u8 flag114, flag115, flag116, flag117;
};

/* matching device: pack the two scalar pairs with ppacw before combining them. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline void clear(Name &n) { n.lo = 0; n.hi = 0; }
static inline Name emptyName() { Name n; clear(n); return n; }

extern "C" void func_00497420(Settings *p)
{
    clear(p->first);
    p->fourth = emptyName();
    clear(p->third);
    clear(p->second);
    clear(p->sixth);
    clear(p->fifth);
    p->rate = 0.97f;
    p->limit = 100.0f;
    p->enabled = 0;
    p->offset = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    p->target = vec4(400.0f, 0.0f, 0.0f, 1.0f);
    p->blend = 0.5f;
    p->active = 0;
    p->near = 3.0f;
    p->middle = 4.0f;
    p->far = 15.0f;
    p->elapsed = 0.0f;
    p->flag114 = 0;
    p->flag115 = 0;
    p->flag116 = 1;
    p->flag117 = 0;
}
