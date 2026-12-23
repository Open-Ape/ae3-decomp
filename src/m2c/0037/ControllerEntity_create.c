#include "common.h"

s128 *func_0041B800();
void ControllerEntity_construct(void *, s32);

void *ControllerEntity_create(s32 arg0) {
    void *p = func_0041B800(0x200);
    ControllerEntity_construct(p, arg0);
    return p;
}
