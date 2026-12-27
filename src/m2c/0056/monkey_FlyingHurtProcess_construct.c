#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK monkey_FlyingHurtProcess_vtable;

/* Prepares the reaction of a flying monkey to a hit from the given direction. */
void monkey_FlyingHurtProcess_construct(void *arg0, s32 arg1, s128 arg2) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_FlyingHurtProcess_vtable;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
}
