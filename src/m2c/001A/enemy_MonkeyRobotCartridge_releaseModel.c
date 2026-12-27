#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Scene_deleteModel();

/* Deletes a live casing model and clears its slot for reuse after expiry or during teardown. */
void enemy_MonkeyRobotCartridge_releaseModel(void *arg0) {
    s32 temp_t7;
    void *var_s0;

    var_s0 = arg0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xA4);
    if (temp_t7 == 0) {
        goto block_2;
    }
    Scene_deleteModel(M2C_FIELD(arg0, s32 *, 0xA0), temp_t7);
    M2C_FIELD(var_s0, s32 *, 0xA4) = 0;
    M2C_FIELD(var_s0, s32 *, 0xA8) = 0;
block_2:
    return;
}
