#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_SlipProcess_construct(void *, s32, void *, s32);

s128 *monkeyProcess_createStumble(s32 arg0, void *arg1) {
    s128 *p = operator_new(0x80);
    monkey_SlipProcess_construct(p, arg0, arg1, 1);
    return p;
}
