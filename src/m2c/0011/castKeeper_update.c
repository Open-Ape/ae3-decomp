#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_update();
M2C_UNK Puppet_updateSimulations();
void (**filmSave_getInstance(M2C_UNK))();

/* Moves the motions and hanging parts of all actors one frame further. */
void castKeeper_update(void *arg0) {
    s32 var_s1;
    void *temp_t7;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 4;
loop_1:
    temp_t7 = M2C_FIELD(var_s0, void **, 0xC);
    if (temp_t7 == NULL) {
        goto block_3;
    }
    Puppet_update(temp_t7);
    Puppet_updateSimulations(M2C_FIELD(var_s0, void **, 0xC));
block_3:
    var_s1 -= 1;
    var_s0 += 0x10;
    if (var_s1 >= 0) {
        goto loop_1;
    }
    return;
}
