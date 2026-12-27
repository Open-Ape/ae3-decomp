#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
void monkey_GrenadeProcess_construct(void *, s32, s32);

void *monkeyProcess_createGrenade(s32 arg0, s32 arg1) {
    void *p = operator_new(0x40);
    monkey_GrenadeProcess_construct(p, arg0, arg1);
    return p;
}
