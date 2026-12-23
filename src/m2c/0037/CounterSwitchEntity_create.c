#include "common.h"

s128 *func_0041B800();
void CounterSwitchEntity_construct(void *, s32);

void *CounterSwitchEntity_create(s32 arg0) {
    void *p = func_0041B800(0x340);
    CounterSwitchEntity_construct(p, arg0);
    return p;
}
