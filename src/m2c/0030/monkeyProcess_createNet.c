#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_NetProcess_construct(void *, s32, s32);

s128 *monkeyProcess_createNet(s32 arg0, s32 arg1) {
    s128 *p = operator_new(0x4C);
    monkey_NetProcess_construct(p, arg0, arg1);
    return p;
}
