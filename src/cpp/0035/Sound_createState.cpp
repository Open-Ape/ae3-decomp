#include "common.h"

extern "C" void *operator_new(s32 size) throw();

struct S_0035FE34 {
    s32 a0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
    s32 a14;
    s32 a18;
    static void *operator new(unsigned int n) { return operator_new(n); }
    S_0035FE34() : a0(0), a4(0), a8(0), aC(0), a14(0x19238291), a18(0) {}
};

extern "C" S_0035FE34 *D_00697F10;

/* Makes the shared data block of the sound system; every access does this first if the block does not exist yet. */
extern "C" void Sound_createState(void *sound)
{
    u8 buf[16];

    D_00697F10 = new S_0035FE34;
}
