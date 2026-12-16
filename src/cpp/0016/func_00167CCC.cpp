#include "common.h"
struct Name {
    u128 a, b;
};
extern "C" {
extern void *D_00649D60;
Name func_0035AB88(const char *) throw();
void func_0027242C(void *, void *) throw();
}
struct B_0020AE70 {
    B_0020AE70(const char *kind, s32 size, const Name &n, s32 z);
    virtual ~B_0020AE70() throw() {}
    virtual void key();
    u8 pad04[0x5C];
};
struct C_006A5F38 {
    void *owner;
    virtual void key();
};
struct C_006A5F50 : B_0020AE70 {
    C_006A5F50();
    virtual void key();
    virtual ~C_006A5F50() throw();
};

C_006A5F50::C_006A5F50() : B_0020AE70("EffectPlacer", 0x60, func_0035AB88("EffectPlacer"), 5)
{
    C_006A5F38 v;
    v.owner = this;
    func_0027242C(D_00649D60, &v);
}
