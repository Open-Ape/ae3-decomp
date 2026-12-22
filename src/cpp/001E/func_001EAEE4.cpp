// Constructor-shaped init: vector at +0x10 (func_004CE020 = _Vector_base ctor), an empty COW std::string at
// +0x2C (D_00772900 = _S_empty_rep_storage, func_00626C70 = ~allocator<char>), then a new 0x14-byte object
// (func_0041B800 = operator new, func_001EAB7C = its constructor) at +0. Placeholder names.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; char *refdata() { return (char *)(this + 1); } char *refcopy() { ref++; return refdata(); } };
struct Unk14;
struct Vec;

extern "C" {
extern Rep D_00772900;
void func_004CE020(Vec *v, const Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void *func_0041B800(u32 n) throw();
void func_001EAB7C(Unk14 *p) throw();
}

struct Unk14 {
#ifdef VERSION_SCPS_15096
    s32 a[4];
#else
    s32 a[5];
#endif
    Unk14() { func_001EAB7C(this); }
};
inline void *operator new(u32, void *p) throw() { return p; }

struct Vec { s32 a, b, c; };

struct String {
    char *p;
};

struct Obj {
    Unk14 *unk0;
    s32 pad4[3];
    Vec v;
#ifndef VERSION_SCPS_15096
    void *unk1C;
#endif
    s32 pad20[3];
    String s;
};

extern "C" void func_001EAEE4(Obj *o)
{
    Alloc a;
    func_004CE020(&o->v, &a);
#ifndef VERSION_SCPS_15096
    o->unk1C = 0;
#endif
    Alloc b;
    o->s.p = D_00772900.refcopy();
    func_00626C70(&b);
#ifdef VERSION_SCPS_15096
    Unk14 *p = (Unk14 *)func_0041B800(0x10);
#else
    Unk14 *p = (Unk14 *)func_0041B800(0x14);
#endif
    func_001EAB7C(p);
    o->unk0 = p;
}
