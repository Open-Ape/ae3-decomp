#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
void StationCameraEntity_construct(void *, s32);

void *StationCameraEntity_create(s32 arg0) {
    void *p;

    p = operator_new(0x340);
    StationCameraEntity_construct(p, arg0);
    return p;
}
