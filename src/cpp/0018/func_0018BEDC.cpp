#include "common.h"

struct Pair {
    u128 a, b;
};

struct Handle {
    char id[4];
};

struct Rec {
    s32 kind;
    s32 value;
    u8 pad8[0xC];
    s32 unk14;
};

extern "C" {
s32 func_001651E4(Handle *h) throw();
Rec *func_0016533C(Handle *h) throw();
void func_0016525C(Handle *h, s32 v) throw();
}
extern "C" Handle *func_0016563C(Handle *, Pair *, void *) throw();

extern "C" s32 func_0018BEDC(Handle *h, Pair *p, void *a, s32 v)
{
    if (func_001651E4(h)) {
        func_0016525C(h, func_0016533C(h)->value);
    }
    Handle result;
    Pair arg(*p);
    func_0016563C(&result, &arg, a);
    *h = result;
    if (!func_001651E4(h)) {
        return 0;
    }
    Rec *r = func_0016533C(h);
    r->value = v;
    r->kind = 2;
    r->unk14 = 0;
    return 1;
}
