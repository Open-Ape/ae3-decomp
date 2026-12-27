#include "common.h"

void *operator_new(s32);
void HeroSwitchEntity_construct(void *, s32);

void *HeroSwitchEntity_create(s32 arg0) {
    void *p = operator_new(0x130);
    HeroSwitchEntity_construct(p, arg0);
    return p;
}
