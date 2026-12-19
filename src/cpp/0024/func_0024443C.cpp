/* Constructs an element (matrix, palette copy and two values) in the next free slot of the owner's arena. */
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Matrix {
    u128 row[4];
};

struct Palette {
    u8 data[0x20];
};

extern "C" {
extern u8 D_006AEB98;
void func_00240D1C(Palette *self, const Palette *src);
}

struct ElemBase {
    void *vtbl;
    ElemBase() { vtbl = &D_006AEB98; }
};

struct Elem : ElemBase {
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
    Matrix m;
    Palette palette;
    Elem(const Matrix &mm, const Palette &pal, s32 a, s32 b) : f4(a), f8(b), fC(0), f10(0), f11(0), m(mm)
    {
        func_00240D1C(&palette, &pal);
        f10 = 0xFF;
        f11 = 0;
    }
};

struct Arena {
    Elem *base;
    Elem *cur;
    s32 count;
    bool HasRoom() { return (u8 *)cur - (u8 *)base < count * (s32)sizeof(Elem); }
};

struct Owner {
    Arena *arena;
};

extern "C" void func_0024443C(Owner *o, const Matrix *m, const Palette *pal, s32 a, s32 b);

void func_0024443C(Owner *o, const Matrix *m, const Palette *pal, s32 a, s32 b)
{
    Elem *p = o->arena->cur;
    bool room = o->arena->HasRoom();
    /* matching device: retail stores the element layout sizes to two unused stack records */
    s32 sizes[4];
    sizes[0] = 0x30;
    sizes[1] = 0x70;
    sizes[2] = 0x80;
    sizes[3] = 0x40;
    if (room) {
        new (p) Elem(*m, *pal, a, b);
        s32 sizes2[4];
        sizes2[0] = 0x30;
        sizes2[1] = 0x70;
        sizes2[2] = 0x80;
        sizes2[3] = 0x40;
        o->arena->cur++;
    }
}
