#include "common.h"

void *operator_new(s32);
void BreathEntity_construct(void *, s32);

void *BreathEntity_create(s32 arg0) {
    void *p = operator_new(0x480);
    BreathEntity_construct(p, arg0);
    return p;
}
