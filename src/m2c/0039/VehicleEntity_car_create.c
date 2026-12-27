#include "common.h"

void VehicleEntity_car_construct(void *, s32);
void *operator_new();

void *VehicleEntity_car_create(s32 arg0) {
    void *p = operator_new(0xDA0);
    VehicleEntity_car_construct(p, arg0);
    return p;
}
