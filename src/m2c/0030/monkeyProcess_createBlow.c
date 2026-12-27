#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_BlowProcess_construct(void *, s32, s32);

s128 *monkeyProcess_createBlow(s32 arg0, s32 arg1) {
    s128 *p = operator_new(0xA0);
    monkey_BlowProcess_construct(p, arg0, arg1);
    return p;
}
