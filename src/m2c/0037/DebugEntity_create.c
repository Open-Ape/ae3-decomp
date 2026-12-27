#include "common.h"

s128 *operator_new();
void DebugEntity_construct(void *, s32);

void *DebugEntity_create(s32 arg0) {
    void *p = operator_new(0x1A0);
    DebugEntity_construct(p, arg0);
    return p;
}
