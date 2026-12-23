#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();
void MagnetCameraEntity_construct(void *, s32);

void *MagnetCameraEntity_create(s32 arg0) {
    void *p = func_0041B800(0x1F0);
    MagnetCameraEntity_construct(p, arg0);
    return p;
}
