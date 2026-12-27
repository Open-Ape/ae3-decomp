#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK monkey_SlipProcess_vtable;

/* Prepares a slip or stumble with the given motion; the callers also pass whether the monkey slides a fixed distance,
 * but that is not kept. */
void monkey_SlipProcess_construct(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_SlipProcess_vtable;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
}
