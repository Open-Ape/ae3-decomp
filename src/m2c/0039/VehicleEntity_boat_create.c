#include "common.h"

void VehicleEntity_boat_construct(void *, s32);
void *func_0041B800();

void *VehicleEntity_boat_create(s32 arg0) {
    void *p = func_0041B800(0xBC0);
    VehicleEntity_boat_construct(p, arg0);
    return p;
}
