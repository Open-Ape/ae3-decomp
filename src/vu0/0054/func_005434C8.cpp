#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Hit {
    Vec point, normal;
    u8 pad20[12], hit;
};
/* Layout inferred from the two segment queries and the endpoint updates. */
struct Segment {
    u8 pad0[0x20];
    Vec start, end;
};
struct Walker {
    u8 pad0[0xA0];
    Segment path;
    u8 padE0[0x6C];
    s32 filter;
};

extern "C" {
void func_0028FFB0(Hit *, Vec, Vec, s32, f32, s32, s32);
f32 func_004748AC(Vec, Vec);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline f32 absolute(f32 x)
{
    f32 r;
    /* matching device: a one-instruction absolute value, scheduled after the vector join. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* A new X beside the X and Y of a vector; rotated, it gives the low half with that X. */
static inline s128 pairX(Vec v, f32 x)
{
    s128 low;
    /* matching device: insert X beside the original Y. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(x), "r"(v));
    return low;
}

static inline Vec setZ(Vec v, f32 z)
{
    s128 hi = m2c_ee_pcpyud((s128)v, (s128)v);
    s128 pair;
    /* matching device: insert Z and retain W. */
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(z), "r"(hi));
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(pair), (s128)v);
}

static inline Vec setW(Vec v, f32 w)
{
    /* matching device: interleave the new W with the original XYZ. */
    s128 t = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(Vec v) { return getX((Vec)m2c_ee_pcpyud((s128)v, 0)); }
static inline bool descending(Vec a, Vec b) { return getZ(a) > getZ(b); }

/* Pushes both ends of the path away from the surfaces found in either direction. */
extern "C" void func_005434C8(Walker *self)
{
    Segment *path = &self->path;
    Hit back, front;
    f32 zero = 0.0f;

    func_0028FFB0(&back, self->path.end, self->path.start, self->filter, zero, 4, 0);
    if (back.hit) {
        Vec normal = setW(back.normal, zero);
        s128 pair = pairX(normal, zero);
        s128 high = m2c_ee_pcpyud((s128)normal, (s128)normal);
        s128 low = m2c_ee_prot3w(pair);
        f32 dot = func_004748AC(normal, unitY());
        /* matching device: count extra uses of the low half, which decides its saved register. */
        asm("" : "+r"(low) : "r"(low), "r"(high));
        /* matching device: join the halves of the flattened normal after the call. */
        Vec flat = (Vec)m2c_ee_pcpyld(high, low);
        if (dot <= 0.001f)
            self->path.start = add(setW(back.point, 1.0f), scale(flat, 1.0f));
    }
    /* matching device: assign the shared zero again, so it keeps one register in both halves. */
    zero = 0.0f;
    func_0028FFB0(&front, path->start, path->end, self->filter, zero, 4, 0);
    if (front.hit) {
        /* The normal of the first query is used here as well. */
        Vec normal = setW(back.normal, zero);
        s128 pair = pairX(normal, zero);
        s128 high = m2c_ee_pcpyud((s128)normal, (s128)normal);
        s128 low = m2c_ee_prot3w(pair);
        f32 dot = func_004748AC(normal, unitY());
        Vec flat = (Vec)m2c_ee_pcpyld(high, low);
        if (absolute(dot) > 0.001f)
            path->start = sub(setW(front.point, 1.0f), scale(flat, 1.0f));
    }
    Vec p = path->start;
    Vec q = path->end;
    if (descending(p, q))
        path->end = setZ(q, getZ(p) + 1.0f);
}
