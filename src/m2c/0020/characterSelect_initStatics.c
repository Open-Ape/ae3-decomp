#include "common.h"
#include "m2c_macros.h"

M2C_UNK StepRunner_construct(M2C_UNK *);
M2C_UNK StepRunner_destruct(M2C_UNK *);
extern M2C_UNK D_006477F0;
extern s32 D_0073B248;

/* Makes or destroys the static objects of this file: the runner of the steps, and the handle of the music, which it
 * sets to 0. */
void characterSelect_initStatics(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        StepRunner_construct(&D_006477F0);
        D_0073B248 = 0;
    }
    if ((temp_s0 | arg0) == 0) {
        StepRunner_destruct(&D_006477F0);
    }
}
