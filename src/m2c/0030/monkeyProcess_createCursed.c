#include "common.h"

void *operator_new(s32);
void monkey_CursedProcess_construct(void *, s32, s32);

void *monkeyProcess_createCursed(s32 arg0, s32 arg1) {
    void *p = operator_new(0x90);
    monkey_CursedProcess_construct(p, arg0, arg1);
    return p;
}
