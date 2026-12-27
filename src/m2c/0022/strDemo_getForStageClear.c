#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(s128 *, void *);

void *strDemo_findUnseen(void *, s32);
/* Name of the real-time demo to show after a stage was cleared, empty if there is none or it was seen already. */
s128 *strDemo_getForStageClear(s128 *arg0, M2C_UNK *arg1) {
    s128 *var_s0;

    var_s0 = arg0;
    Octaword_fromText(var_s0, strDemo_findUnseen(arg1, 1));
    return var_s0;
}
