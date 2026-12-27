#include "common.h"

void VehicleEntity_robot_construct(void *, s32);
void *operator_new(s32);

/* Makes a robot from its settings, for a script or when a destroyed robot returns. */
void *VehicleEntity_robot_create(s32 arg0) {
    void *p;

    p = operator_new(0xD80);
    VehicleEntity_robot_construct(p, arg0);
    return p;
}
