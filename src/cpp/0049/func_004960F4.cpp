#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec4;

/* A lane reference keeps the vector pointer and the lane index in its own stack slot. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

/* matching device: the game's lane read (nop x3, mtsab, qfsrv, sll). The shift works in place, so the lane stays
   in an integer register until it is used. */
inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%0,0" : "=r"(f) : "0"(t));
    return f;
}

/* matching device: the bits of a float in an integer register, without a memory round trip. */
static inline s32 Bits(f32 f)
{
    s32 r;
    __asm__("" : "=r"(r) : "0"(f));
    return r;
}

/* matching device: pack one pair of words. */
static inline v4si Pair(s32 lo, f32 hi)
{
    v4si r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

/* Four candidate cells for each of the eight cells of the arena (four columns by two rows). */
struct Grid {
    s32 choices[8][4];
};

struct Object {
    u8 pad[0xF0];
    Vec4 pos;
};

extern "C" {
extern Grid D_006C3DB0;
extern u8 D_00698E48[]; /* random generator */
s32 func_0036F508(void *, s32, s32);

/* Picks a random candidate for the cell the object stands in and returns the centre of that cell. */
s128 func_004960F4(Object *self)
{
    f32 left = -115.0f, top = -65.0f;
    f32 width = 57.5f, depth = 70.0f;
    f32 px = self->pos[0], pz = self->pos[2];
    s32 col = (s32)((px - left) / width);
    s32 row = (s32)((pz - top) / depth);
    s32 index = col + row * 4;
    s32 first = 0;
    index = first < index ? index : first;
    index = index < 8 ? index : 7;

    Grid grid = D_006C3DB0;
    s32 cell = grid.choices[index][func_0036F508(D_00698E48, 0, 4)];
    col = cell % 4;
    row = cell / 4;

    f32 x = col;
    f32 z = row;
    z = z * depth + -65.0f;
    x = x * width + -115.0f;
    z += 35.0f;
    x += 28.75f;

    s32 word = Bits(x);
    /* matching device: the column variable is reused for the bits of z, which picks its register. */
    col = Bits(z);
    v4si xy = Pair(word, 0.0f);
    v4si zw = Pair(col, 0.0f);
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}
}
