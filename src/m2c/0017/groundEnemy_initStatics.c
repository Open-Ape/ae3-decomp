#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(s128 *, M2C_UNK *);
extern M2C_UNK D_006CEE88;
extern s128 D_00732080;

/* At startup, prepares the shared motion end options used by the ground enemy's completion callbacks. */
void groundEnemy_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00732080, &D_006CEE88);
    }
}
