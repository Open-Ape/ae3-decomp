/* matching device: -fno-delete-null-pointer-checks for instruction scheduling and register allocation. */
#include "common.h"

typedef unsigned int size_t;
void *operator new(size_t);

/* The object layout is inferred from the 0x390-byte allocation and the copied fields. */
struct Name {
    u128 a, b;
};
struct Flags {
    u8 a;
    s8 b;
    s8 c;
    s8 d;
};
struct Obj {
    void *vt;
    u8 pad4[0xC];
    Name name;
    u8 pad30[0x20];
    u8 unk50[0x380 - 0x50];
    u8 unk380[0x8];
    Flags flags;
    u8 pad38C[0x390 - 0x38C];
};

extern "C" void *D_006A5E40;
extern "C" void *SpriteEmitter_vtable;
extern "C" void func_0049FAC0(Obj *, const Obj *) throw();
extern "C" void func_0016142C(void *) throw();
extern "C" void *func_00162028(void *, s32) throw();
extern "C" void func_0016C97C(void *) throw();

/* matching device: retain sign extension even though the destination only takes a byte. */
static inline int readFlag(const s8 *p)
{
    int value;
    asm("lb %0,%1" : "=r"(value) : "m"(*p));
    return value;
}

extern "C" Obj *SpriteEmitter_clone(const Obj *src, const Name *name)
{
    Obj *o = (Obj *)operator new(sizeof(Obj));
    func_0049FAC0(o, src);
    o->vt = &D_006A5E40;
    func_0016142C(o->unk50);
    func_00162028(o, (s32)src);
    o->vt = &SpriteEmitter_vtable;
    func_0016C97C(o->unk380);
    if (o != src) {
        /* matching device: keep all four bytes in their original temporary registers. */
        register int a asm("t7");
        register int b asm("t3");
        register int c asm("t4");
        register int d asm("t5");
        b = readFlag(&src->flags.b);
        c = readFlag(&src->flags.c);
        d = readFlag(&src->flags.d);
        a = src->flags.a;

        o->flags.b = b;
        o->flags.c = c;
        o->flags.d = d;
        o->flags.a = a;
    }
    if (o != 0) {
        o->name = *name;
    }
    return o;
}
