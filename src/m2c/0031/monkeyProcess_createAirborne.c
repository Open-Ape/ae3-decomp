#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new(s32);
void monkey_AirborneProcess_construct(void *, s32, s32);

void *monkeyProcess_createAirborne(s32 arg0, s32 arg1) {
    void *p = operator_new(0x40);
    monkey_AirborneProcess_construct(p, arg0, arg1);
    return p;
}
