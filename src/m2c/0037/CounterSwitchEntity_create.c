#include "common.h"

s128 *operator_new();
void CounterSwitchEntity_construct(void *, s32);

void *CounterSwitchEntity_create(s32 arg0) {
    void *p = operator_new(0x340);
    CounterSwitchEntity_construct(p, arg0);
    return p;
}
