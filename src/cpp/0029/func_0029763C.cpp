// func_0029763C and func_00297710: constructor of the class whose vtable is at 0x006AFF00 (base-object and
// complete-object copies). Creates the "monitor" (kind 1) or "gallery_text" resource for the given kind.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
typedef unsigned int size_t;

void *operator new(size_t);

extern "C" {
extern const char D_006F0D80[]; // ""
extern const char D_006F0D88[]; // "monitor"
extern const char D_006F0D90[]; // "gallery_text"
extern const void *D_006F0D70[];
}

struct B_0052A418 {
    B_0052A418(s32 a, s32 b, const char *name, s32 c, s32 d) throw();
    virtual void key();
    u8 pad004[0x130];
};

struct B_002A7A24 {
    s32 f00;
    B_002A7A24(const char *name, const void *data, s32 a, s32 b, s32 c) throw();
};

struct Holder {
    B_002A7A24 *p;
    Holder() {}
    void operator=(B_002A7A24 *q) { p = q; }
};

struct C_006AFF00 : B_0052A418 {
    s32 kind;
    s32 f138;
    s32 f13C;
    Holder f140;
    C_006AFF00(s32 k, s32 a, s32 d);
    virtual void key();
};

C_006AFF00::C_006AFF00(s32 k, s32 a, s32 d) : B_0052A418(0, 1, D_006F0D80, 9, d)
{
    kind = k;
    f13C = 1;
    f138 = a;
    const void *data = D_006F0D70[k];
    f140 = new B_002A7A24(k == 1 ? D_006F0D88 : D_006F0D90, data, 0, 0, 1);
}
