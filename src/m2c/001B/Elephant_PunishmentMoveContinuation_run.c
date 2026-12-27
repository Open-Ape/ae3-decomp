#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00735830;

/* When the retreat move ends, queues the shared animation option for the elephant's first motion layer. */
void Elephant_PunishmentMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(arg2, s32 *, 0x38), &D_00735830, 0, 0);
}
