#include "common.h"

void VehicleEntity_tank_construct(void *, s32);
void *operator_new(s32);

void *VehicleEntity_tank_create(s32 arg0) {
    void *p;

    p = operator_new(0xB60);
    VehicleEntity_tank_construct(p, arg0);
    return p;
}
