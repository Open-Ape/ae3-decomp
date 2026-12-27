#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Forwards the result and robot machine to the optional callback when a flash finishes. */
void enemy_MonkeyRobotFlashEnd_onComplete(void *arg0, s32 arg1) {
    void (***temp_t7)(void *, s32, s32);

    temp_t7 = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    (**temp_t7)(temp_t7, arg1, M2C_FIELD(arg0, s32 *, 4));
block_2:
    return;
}
