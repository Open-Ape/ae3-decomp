#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
void monkey_FlyingProcess_construct(void *, void *);

void *monkeyProcess_createFlying(void *arg0) {
    void *p = operator_new(0x40);
    monkey_FlyingProcess_construct(p, arg0);
    return p;
}
