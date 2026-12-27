#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006D3A20;
extern M2C_UNK D_00734110;

/* Builds the puppet option name used when an attack arc ends. */
void enemyAttack_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00734110, &D_006D3A20);
    }
}
