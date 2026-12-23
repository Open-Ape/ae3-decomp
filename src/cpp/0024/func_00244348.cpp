/* Constructs an element (flag, center, radius, a second vector and two words) in the next free slot of the owner's arena when the
   flag is set. */
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

extern "C" {
extern u8 D_006AEBD0;
u128 func_0044C3C8(u128 v, f32 w);
}

struct ElemBase {
    void *vtbl;
    ElemBase() { vtbl = &D_006AEBD0; }
};

struct Elem : ElemBase {
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
    u8 pad12[0xE];
    u128 value;
    u128 extra;
    u8 pad40[0x40];
    Elem(u8 flag, u128 v, u128 w, f32 radius, s32 a, s32 b) : f4(a), f8(b), fC(0), f10(flag), f11(flag)
    {
        value = func_0044C3C8(v, radius);
        extra = w;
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

extern "C" void func_00244348(Owner *o, u8 flag, u128 v, u128 w, f32 radius, s32 a, s32 b);

void func_00244348(Owner *o, u8 flag, u128 v, u128 w, f32 radius, s32 a, s32 b)
{
    if (!flag)
        return;
    Elem *p = o->arena->cur;
    bool room = o->arena->HasRoom();
    /* matching device: retail stores the element layout sizes to two unused stack records */
    s32 sizes[4];
    sizes[0] = 0x30;
    sizes[1] = 0x70;
    sizes[2] = 0x80;
    sizes[3] = 0x40;
    if (room) {
        new (p) Elem(flag, v, w, radius, a, b);
        s32 sizes2[4];
        sizes2[0] = 0x30;
        sizes2[1] = 0x70;
        sizes2[2] = 0x80;
        sizes2[3] = 0x40;
        o->arena->cur++;
    }
}
