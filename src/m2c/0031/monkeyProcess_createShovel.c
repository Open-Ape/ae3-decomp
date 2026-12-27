#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK **operator_new();
void monkey_ShovelProcess_construct(void *, s32, s32, s32);

void *monkeyProcess_createShovel(s32 arg0, s32 arg1, s32 arg2) {
    void *p = operator_new(0xA0);
    monkey_ShovelProcess_construct(p, arg0, arg1, arg2);
    return p;
}
