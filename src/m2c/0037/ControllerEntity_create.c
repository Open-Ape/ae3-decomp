#include "common.h"

s128 *operator_new();
void ControllerEntity_construct(void *, s32);

void *ControllerEntity_create(s32 arg0) {
    void *p = operator_new(0x200);
    ControllerEntity_construct(p, arg0);
    return p;
}
