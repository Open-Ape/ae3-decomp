#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
void PlatformEntity_construct(void *, s32);

void *PlatformEntity_create(s32 arg0) {
    void *p = operator_new(0x610);
    PlatformEntity_construct(p, arg0);
    return p;
}
