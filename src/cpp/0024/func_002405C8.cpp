#include "common.h"
#include "placeholder.h"

extern "C" void func_00240280(void);

extern s32 D_006490CC;

extern "C" void func_002405C8(s128 arg0) {
    func_00240280();
    FIELD(D_006490CC, s128, 0x20) = arg0;
}
