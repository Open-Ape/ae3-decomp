// func_00365734: D_00698028 = new Obj(std::string(D_00714980), D_00697F3C, func_00363290()) (placeholder names).
// Obj is { std::string name; s32 f4; s32 f8; s32 fC; u8 f10; }; its constructor default-constructs the name
// (empty-rep refcopy of D_00772900), sets the fields and assigns the name in its body.
// func_0041B800 = operator new, func_00627128 = basic_string(const char *, const allocator &),
// func_00627718 = basic_string::assign, func_00626D48 = _Rep::_M_dispose, func_00626C70 = ~allocator,
// func_00626C68 = ~_Alloc_hider.
#include "common.h"

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep {
    s32 len, cap, ref;
    char *refcopy() { ++ref; return (char *)(this + 1); }
};
struct Str { char *p; } __attribute__((aligned(16)));
struct Obj {
    char *name;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
};
extern "C" {
void *func_0041B800(s32 size);
void func_00627128(Str *s, const char *str, Alloc *a);
Obj *func_00627718(Obj *o, Str *s);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(Str *s);
s32 func_00363290(void);
extern char D_00714980[];
extern s32 D_00697F3C;
extern Obj *D_00698028;
extern Rep D_00772900;
}

extern "C" void func_00365734(void)
{
    Obj *o = (Obj *)func_0041B800(0x14);
    Str s;
    Alloc a;
    Alloc a2;
    s32 x;
    s32 y;

    func_00627128(&s, D_00714980, &a);
    x = D_00697F3C;
    y = func_00363290();
    o->name = D_00772900.refcopy();
    func_00626C70(&a2);
    o->f8 = x;
    o->fC = y;
    o->f4 = 0;
    o->f10 = 0;
    func_00627718(o, &s);
    D_00698028 = o;
    func_00626D48((Rep *)s.p - 1, &a2);
    func_00626C70(&a2);
    func_00626C68(&s);
}
