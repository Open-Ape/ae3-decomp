#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00732B10;

/* Queues the end option for the puppet when the rush is over, so that the running motion goes on to its last part. */
void enemy_Butanko_ImpulseMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(arg2, void **, 0x30), &D_00732B10, 0, 0);
}
