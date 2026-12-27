#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_MeleeProcess_construct(void *, s32, s32, u8);

s128 *monkeyProcess_createMelee(s32 arg0, s32 arg1, u8 arg2) {
    s128 *p = operator_new(0x90);
    monkey_MeleeProcess_construct(p, arg0, arg1, arg2);
    return p;
}
