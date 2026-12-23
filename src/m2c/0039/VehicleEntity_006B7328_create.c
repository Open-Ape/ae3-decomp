#include "common.h"

void VehicleEntity_006B7328_construct(void *, s32);
void *func_0041B800(s32);

void *VehicleEntity_006B7328_create(s32 arg0) {
    void *p;

    p = func_0041B800(0xD80);
    VehicleEntity_006B7328_construct(p, arg0);
    return p;
}
