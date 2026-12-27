#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
void monkey_ShootProcess_construct(void *, s32, s32, s32);

void *monkeyProcess_createParalyzer(s32 arg0, s32 arg1) {
    void *p = operator_new(0x70);
    monkey_ShootProcess_construct(p, arg0, arg1, 1);
    return p;
}
