#include "common.h"

void VehicleEntity_car_construct(void *, s32);
void *func_0041B800();

void *VehicleEntity_car_create(s32 arg0) {
    void *p = func_0041B800(0xDA0);
    VehicleEntity_car_construct(p, arg0);
    return p;
}
