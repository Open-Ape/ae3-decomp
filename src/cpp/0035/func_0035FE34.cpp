#include "common.h"

extern "C" void *func_0041B800(s32 size) throw();

struct S_0035FE34 {
    s32 a0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
    s32 a14;
    s32 a18;
    static void *operator new(unsigned int n) { return func_0041B800(n); }
    S_0035FE34() : a0(0), a4(0), a8(0), aC(0), a14(0x19238291), a18(0) {}
};

extern "C" S_0035FE34 *D_00697F10;

extern "C" void func_0035FE34(void *sound)
{
    u8 buf[16];

    D_00697F10 = new S_0035FE34;
}
