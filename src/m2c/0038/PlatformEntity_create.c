#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();
void PlatformEntity_construct(void *, s32);

void *PlatformEntity_create(s32 arg0) {
    void *p = func_0041B800(0x610);
    PlatformEntity_construct(p, arg0);
    return p;
}
