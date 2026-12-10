#include "common.h"
#include "placeholder.h"

extern "C" void func_00240280(void);

extern s32 D_006490CC;

extern "C" void func_002405F8(s128 arg0, s128 arg1) {
    func_00240280();
    FIELD(D_006490CC, s128, 0x50) = arg1;
    FIELD(D_006490CC, s128, 0x40) = arg0;
    FIELD(D_006490CC, s8, 0x30) = 1;
}
