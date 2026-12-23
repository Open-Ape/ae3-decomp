// func_002348E0: static construction for this file's globals (first argument 1 constructs; the second is the
// priority, 0xFFFF): three tables of horizontal offsets, five names and five positions.
#include "m2c_ee_packed.h"

inline void *operator new(unsigned int, void *p) { return p; }

struct Vec4 {
    s128 v;

    Vec4(f32 x, f32 y, f32 z, f32 w) { v = pack(x, y, z, w); }

    static s128 pack(f32 x, f32 y, f32 z, f32 w)
    {
        s128 r = (s128)__builtin_mips5900_ppacw((m2c_ee_v4si)m2c_ee_ppacw_bits(w, z),
                                                (m2c_ee_v4si)m2c_ee_ppacw_bits(y, x));
        return r;
    }
};

struct Name;

extern "C" {
void Octaword_fromText(Name *, const char *);
extern const char D_006E8940[], D_006E8958[], D_006E8970[], D_006E8988[], D_006E89A0[];
}

struct Name {
    s128 words[2];

    Name(const char *text) { Octaword_fromText(this, text); }
};

extern "C" {
extern Vec4 D_00647CB0[15][4];
extern Vec4 D_00648070[15][3];
extern Vec4 D_00648340[15][2];
extern Name D_006487F0[5];
extern Vec4 D_00648890[5];
}

/* The offsets are whole pixels of a 512-pixel line. */
#define PUT(px) new (p++) Vec4((px) / 512.0f, 0, 0, 0);

/* matching device: expand each row in place and keep its start and cursor apart, as a compiler-generated array
 * initialisation does. The number of instructions decides where the compiler starts a new base address. */
#define ROW2(a, b) { Vec4 *first = *row; Vec4 *p = first; PUT(a) PUT(b) ++row; }
#define ROW3(a, b, c) { Vec4 *first = *row; Vec4 *p = first; PUT(a) PUT(b) PUT(c) ++row; }
#define ROW4(a, b, c, d) { Vec4 *first = *row; Vec4 *p = first; PUT(a) PUT(b) PUT(c) PUT(d) ++row; }

extern "C" void func_002348E0(s32 init, s32 priority)
{
    /* The Japanese version has no tables of offsets: it constructs only the names and the positions. */
#ifndef VERSION_SCPS_15096
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Vec4 (*table)[4] = D_00647CB0;
        Vec4 (*row)[4] = table;
        ROW4(0, 0, 0, 0)
        ROW4(0, 0, 0, 0)
        ROW4(22, 0, 12, 4)
        ROW4(22, 0, 12, -10)
        ROW4(28, 6, 20, 12)
        ROW4(32, 2, 20, -2)
        ROW4(18, 4, 2, -20)
        ROW4(6, 4, 20, 20)
        ROW4(20, 8, 16, -22)
        ROW4(28, 0, 20, 0)
        ROW4(32, 0, 20, -33)
        ROW4(18, 0, 2, -20)
        ROW4(6, 4, 20, -14)
        ROW4(20, 0, 16, -30)
        ROW4(8, -8, 28, 8)
    }
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Vec4 (*table)[3] = D_00648070;
        Vec4 (*row)[3] = table;
        ROW3(0, -8, 8)
        ROW3(0, 0, 0)
        ROW3(-8, 16, 2)
        ROW3(0, 0, 0)
        ROW3(-4, 16, 16)
        ROW3(-8, 12, 8)
        ROW3(-4, 12, 18)
        ROW3(-6, 4, 10)
        ROW3(-2, 12, 6)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
        ROW3(0, 0, 0)
    }
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Vec4 (*table)[2] = D_00648340;
        Vec4 (*row)[2] = table;
        ROW2(0, 16)
        ROW2(0, 0)
        ROW2(-4, 12)
        ROW2(30, 36)
        ROW2(0, 26)
        ROW2(-20, 20)
        ROW2(16, 26)
        ROW2(34, 20)
        ROW2(30, 16)
        ROW2(32, 38)
        ROW2(42, 30)
        ROW2(44, 38)
        ROW2(36, 32)
        ROW2(45, 40)
        ROW2(16, 8)
    }
#endif
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Name *table = D_006487F0;
        Name *p = table;
        new (p) Name(D_006E8940);
        ++p;
        new (p) Name(D_006E8958);
        ++p;
        new (p) Name(D_006E8970);
        ++p;
        new (p) Name(D_006E8988);
        ++p;
        new (p) Name(D_006E89A0);
        ++p;
    }
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Vec4 *table = D_00648890;
        Vec4 *p = table;
        new (p) Vec4(9.771832f, 0, 12, 0);
        ++p;
        new (p) Vec4(-5.831096f, 0, 12, 0);
        ++p;
        new (p) Vec4(16.4581f, 0, -3.355274f, 0);
        ++p;
        new (p) Vec4(-17.858366f, 0, 5.031433f, 0);
        ++p;
        new (p) Vec4(0.385928f, 0, -6.866293f, 0);
        ++p;
    }
}
