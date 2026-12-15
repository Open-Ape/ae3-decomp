#include "common.h"

typedef struct { u8 data[0x20]; } Obj;
void func_0025D074(Obj *);
s32 func_0025D380(Obj *, s32);
s32 func_0025D3CC(Obj *, s32);

s32 func_002219F0(void) {
    Obj o;
    s32 a;
    func_0025D074(&o);
    a = func_0025D380(&o, 1);
    return func_0025D3CC(&o, 1) * 35 / a;
}
