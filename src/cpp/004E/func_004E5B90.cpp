#include "common.h"

extern "C" {
extern char D_006AE2A8[];
extern char D_006AE2C8[];
extern char D_006AE2F0[];
extern char D_006AE318[];
void func_0015A63C(void *) throw();
}

struct Name {
    u128 v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};

struct M38 {
    s32 f38;
    void *vt3C;
    void *vt40;
    void *vt44;
    M38()
    {
        func_0015A63C(this);
    }
};

inline void *operator new(unsigned int, void *p) { return p; }

struct Obj {
    void *vt;
    bool b4;
    u8 pad5[0xB];
    Name name;
    s32 f30;
    u8 pad34[4];
    M38 m38;
    Obj(const Name &n, s32 a) : vt(D_006AE2A8), b4(false), name(n), f30(a)
    {
        m38.vt3C = D_006AE318;
        m38.vt40 = D_006AE2F0;
        m38.vt44 = D_006AE2C8;
    }
};

extern "C" void func_004E5B90(void *p, Name n, s32 a)
{
    new (p) Obj(n, a);
}
