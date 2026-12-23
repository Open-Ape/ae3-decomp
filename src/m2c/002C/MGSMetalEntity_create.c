#include "common.h"

void *func_0041B800(s32);
void MGSMetalEntity_construct(void *, s32);

void *MGSMetalEntity_create(s32 arg0) {
    void *p = func_0041B800(0x360);
    MGSMetalEntity_construct(p, arg0);
    return p;
}
