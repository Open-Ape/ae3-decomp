#include "common.h"

void *operator_new(s32);
void monkey_BerserkProcess_construct(void *, s32, s32, u8);

void *monkeyProcess_createBerserk(s32 arg0, s32 arg1, u8 arg2) {
    void *p = operator_new(0x80);
    monkey_BerserkProcess_construct(p, arg0, arg1, arg2);
    return p;
}
