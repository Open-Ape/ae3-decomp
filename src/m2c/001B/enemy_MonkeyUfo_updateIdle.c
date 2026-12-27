#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Calls the player interface during idle and discards the result. */
s32 enemy_MonkeyUfo_updateIdle(void *arg0) {
    M2C_UNK (***temp_a0)(M2C_UNK);

    temp_a0 = M2C_FIELD(arg0, M2C_UNK (****)(M2C_UNK), 0x6E0);
    (**temp_a0)(temp_a0);
    return 0;
}
