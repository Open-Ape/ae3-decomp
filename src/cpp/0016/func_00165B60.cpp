#include "common.h"

struct Name { s128 q0; s128 q10; };
struct Msg { Name b; s32 h20; s32 h24; s32 h28; s32 h2C; };
struct O {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual s32 f6(Msg *);
};

extern "C" {
extern char D_006CDC10[];
void Octaword_fromText(Name *, const char *);

void func_00165B60(O *o, s32 a)
{
    Msg m;
    Name b;
    Octaword_fromText(&b, D_006CDC10);
    m.b = b;
    m.h20 = a;
    m.h24 = 100;
    m.h28 = 0;
    m.h2C = 0;
    o->f6(&m);
}
}
