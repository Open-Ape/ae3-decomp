#include "common.h"

void *func_0041B800(s32);
void CarEntity_construct(void *, s32);

void *CarEntity_create(s32 arg0) {
    void *p = func_0041B800(0x430);
    CarEntity_construct(p, arg0);
    return p;
}
