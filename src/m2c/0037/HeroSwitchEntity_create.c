#include "common.h"

void *func_0041B800(s32);
void HeroSwitchEntity_construct(void *, s32);

void *HeroSwitchEntity_create(s32 arg0) {
    void *p = func_0041B800(0x130);
    HeroSwitchEntity_construct(p, arg0);
    return p;
}
