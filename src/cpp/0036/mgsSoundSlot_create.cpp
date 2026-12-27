// mgsSoundSlot_create: D_00698028 = new Obj(std::string(D_00714980), D_00697F3C, sound_getMgsSaruHdBuffer()) (placeholder names).
// Obj is { std::string name; s32 f4; s32 f8; s32 fC; u8 f10; }; its constructor default-constructs the name
// (empty-rep refcopy of D_00772900), sets the fields and assigns the name in its body.
// operator_new = operator new, string_constructWithCString = basic_string(const char *, const allocator &),
// string_assign = basic_string::assign, string_Rep_M_dispose = _Rep::_M_dispose, allocator_destruct_Char = ~allocator,
// allocator_destruct_base_Char = ~_Alloc_hider.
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
void *operator_new(s32 size);
void string_constructWithCString(Str *s, const char *str, Alloc *a);
Obj *string_assign(Obj *o, Str *s);
void string_Rep_M_dispose(Rep *r, Alloc *a);
void allocator_destruct_Char(Alloc *a);
void allocator_destruct_base_Char(Str *s);
s32 sound_getMgsSaruHdBuffer(void);
extern char D_00714980[];
extern s32 D_00697F3C;
extern Obj *D_00698028;
extern Rep D_00772900;
}

extern "C" void mgsSoundSlot_create(void)
{
    Obj *o = (Obj *)operator_new(0x14);
    Str s;
    Alloc a;
    Alloc a2;
    s32 x;
    s32 y;

    string_constructWithCString(&s, D_00714980, &a);
    x = D_00697F3C;
    y = sound_getMgsSaruHdBuffer();
    o->name = D_00772900.refcopy();
    allocator_destruct_Char(&a2);
    o->f8 = x;
    o->fC = y;
    o->f4 = 0;
    o->f10 = 0;
    string_assign(o, &s);
    D_00698028 = o;
    string_Rep_M_dispose((Rep *)s.p - 1, &a2);
    allocator_destruct_Char(&a2);
    allocator_destruct_base_Char(&s);
}
