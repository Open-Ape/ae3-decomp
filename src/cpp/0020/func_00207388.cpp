// func_00207388: draws a debug marker of the kind's colour at a position, and the kind's label 3 units above it.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* Packs the low words of two floats into the low doubleword. */
static inline u128 PackPair(f32 high, f32 low)
{
    u128 r;
    /* matching device: ppacw reads the two float values from general registers, which C cannot express. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(high), "r"(low));
    return r;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = PackPair(y, x);
    u128 zw = PackPair(w, z);

    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline f32 GetY(v4si v)
{
    f32 f;
    /* matching device: reads the rotated y word as a float; C has no lane read that emits this sll. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(__builtin_mips5900_prot3w(v)));
    return f;
}

static inline v4si SetY(v4si v, f32 y)
{
    v4si t;
    /* matching device: interleaves the float y with the vector's x; the builtin does not take a float. */
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (v4si)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

struct Labels {
    const char *name[12];
};

extern const Labels D_006DE7A8;
/* matching device: both take their vectors as v4si here; the definitions elsewhere use s128 (same registers). */
extern "C" void func_00247D3C(DbgDraw *, v4si pos, v4si colour, s32, f32 size) throw();
extern "C" void func_00247918(DbgDraw *, v4si pos, const char *text, s32) throw();

extern "C" void func_00207388(v4si pos, s32 kind)
{
    f32 labelHeight = 3.0f;
    Labels labels = D_006DE7A8;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 half = 0.5f;
    v4si colors[12];

    colors[0] = Vec4(zero, zero, one, one);
    colors[1] = Vec4(zero, one, zero, one);
    colors[2] = Vec4(zero, one, one, one);
    colors[3] = Vec4(one, zero, zero, one);
    colors[4] = Vec4(one, zero, one, one);
    colors[5] = Vec4(one, one, zero, one);
    colors[6] = Vec4(one, one, one, one);
    colors[7] = Vec4(zero, zero, half, one);
    colors[8] = Vec4(zero, half, zero, one);
    colors[9] = Vec4(zero, one, zero, one);
    colors[10] = Vec4(zero, zero, one, one);
    colors[11] = Vec4(zero, zero, one, one);

    /* matching device: the table and entry pointers are separate variables; indexing colors directly swaps
       the order of the two address instructions. */
    const v4si *table = colors;
    DbgDraw &draw = GetD_0072C6E0();
    const v4si *colour = table + kind;

    func_00247D3C(&draw, pos, *colour, 0, one);
    func_00247918(&draw, SetY(pos, GetY(pos) + labelHeight), labels.name[kind], -1);
}
