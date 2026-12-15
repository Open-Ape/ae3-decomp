#include "common.h"

struct Config {
    s32 f0;
    u8 pad4[8];
    s32 fC;
};

struct Obj;

extern "C" {
extern Config D_00649910;
void func_005B0258(Obj *, s32, s32, s32, u128, u128);
}

extern "C" Obj *func_0034A70C(s32 id, u128 a, u128 b)
{
    /* matching device: register pin plus an empty asm that uses it; retail keeps id in s2 and the new object in s3 */
    register s32 keep __asm__("$18") = id;
    Obj *o = (Obj *)operator new(0x260);
    __asm__("" : "+r"(keep));
    func_005B0258(o, keep, D_00649910.f0, D_00649910.fC, a, b);
    return o;
}
