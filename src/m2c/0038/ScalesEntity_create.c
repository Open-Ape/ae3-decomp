#include "common.h"

void *func_0041B800(s32);
void ScalesEntity_construct(void *, s32);

void *ScalesEntity_create(s32 arg0) {
    void *p = func_0041B800(0x330);
    ScalesEntity_construct(p, arg0);
    return p;
}
