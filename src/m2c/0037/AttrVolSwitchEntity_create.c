#include "common.h"

void *operator_new(s32);
void AttrVolSwitchEntity_construct(void *, s32);

void *AttrVolSwitchEntity_create(s32 arg0) {
    void *p = operator_new(0x650);
    AttrVolSwitchEntity_construct(p, arg0);
    return p;
}
