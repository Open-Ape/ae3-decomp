/* matching device: -fforce-addr for instruction scheduling and register allocation. */
// func_006181A4 / func_00618234: complete and deleting destructors of a placeholder class (vtable D_006B71E8; a
// second vtable pointer at +0x60 owns a polymorphic object at +0x68; base vtables D_006A2E98 / D_006A32A8 restored at
// the end); the base-object copy is not in the retail program.
#include "common.h"

extern "C" {
void _ZdlPv(void *);
void func_0020B3B8(void *) throw();
void func_00388608(void *) throw();
extern char D_006A8A68[];
extern char D_006B7220[];
extern char D_006A2E98[];
extern char D_006A32A8[];
}

struct Owned {
    virtual ~Owned();
};

struct Holder {
    void *vt;
    s32 f4;
    Owned *obj;
    void Release()
    {
        vt = D_006B7220;
        Owned *o = obj;
        if (o)
            delete obj;
    }
};

struct B_006181A4 {
    u8 pad4[0x5C];
    Holder h;
    u8 pad6C[0x34];
    u8 fA0[0x50];
    u8 fF0[0xC];
    void *vtFC;
    virtual void key();
    virtual ~B_006181A4();
};

B_006181A4::~B_006181A4()
{
    vtFC = D_006A8A68;
    func_0020B3B8(fF0);
    Holder *hp = &h;
    hp->Release();
    func_00388608(fA0);
    h.vt = D_006A32A8;
    *(void **)this = D_006A2E98;
}
