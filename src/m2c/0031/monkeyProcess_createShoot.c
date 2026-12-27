#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK **operator_new();
void monkey_ShootProcess_construct(void *, s32, s32, s32);

void *monkeyProcess_createShoot(s32 arg0, s32 arg1) {
    void *p = operator_new(0x70);
    monkey_ShootProcess_construct(p, arg0, arg1, 0);
    return p;
}
