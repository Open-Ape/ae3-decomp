#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Gives the motion for a turn from the motion settings of the monkey: swimming, or left or right, each for standing
 * and for running. */
s32 monkey_TurnProcess_chooseMotion(void *arg0) {
    s32 temp_t5;
    s32 var_v0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    temp_t5 = M2C_FIELD(temp_t7, s32 *, 0x10);
    var_v0 = temp_t5 + 0x1C0;
    if (M2C_FIELD(temp_t7, s32 *, 0x40) == 1) {
        goto block_4;
    }
    if (M2C_FIELD(arg0, u8 *, 0x64) == 0) {
        goto block_5;
    }
    var_v0 = temp_t5 + 0x180;
    if (M2C_FIELD(arg0, f32 *, 0x58) < 0.0f) {
        goto block_4;
    }
    var_v0 = temp_t5 + 0x160;
block_4:
    return var_v0;
block_5:
    var_v0 = temp_t5 + 0x200;
    if (M2C_FIELD(arg0, f32 *, 0x58) < 0.0f) {
        goto block_4;
    }
    return temp_t5 + 0x1E0;
}
