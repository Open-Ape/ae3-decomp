#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
void MagnetCameraEntity_construct(void *, s32);

void *MagnetCameraEntity_create(s32 arg0) {
    void *p = operator_new(0x1F0);
    MagnetCameraEntity_construct(p, arg0);
    return p;
}
