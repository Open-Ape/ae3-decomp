#include "common.h"

void *func_0041B800(s32);
void AttrVolSwitchEntity_construct(void *, s32);

void *AttrVolSwitchEntity_create(s32 arg0) {
    void *p = func_0041B800(0x650);
    AttrVolSwitchEntity_construct(p, arg0);
    return p;
}
