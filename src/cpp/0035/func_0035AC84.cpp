#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern u8 D_0072BFB4;
Name Octaword_fromText(const char *s) throw();
}

struct Inner {
    char *str;
    u8 pad04[0x1C];
    Name name;
};

struct Outer {
    Inner *p;
};

extern "C" Name *func_0035AC84(Outer *o)
{
    Inner *in = o->p;

    in->str[((s32 *)in->str)[-3]] = D_0072BFB4;
    in->name = Octaword_fromText(in->str);
    return &o->p->name;
}
