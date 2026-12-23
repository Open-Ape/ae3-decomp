#include "common.h"

void VehicleEntity_tank_construct(void *, s32);
void *func_0041B800(s32);

void *VehicleEntity_tank_create(s32 arg0) {
    void *p;

    p = func_0041B800(0xB60);
    VehicleEntity_tank_construct(p, arg0);
    return p;
}
