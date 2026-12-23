#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(s32);
void SubCameraEntity_construct(void *, s32);

void *SubCameraEntity_create(s32 arg0) {
    void *p;

    p = func_0041B800(0xE0);
    SubCameraEntity_construct(p, arg0);
    return p;
}
