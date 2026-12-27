#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_0071A2E0;
extern M2C_UNK D_0071A2F0;
extern M2C_UNK D_0071A308;
extern M2C_UNK D_0071A320;
extern M2C_UNK D_00745180;
extern M2C_UNK D_007451A0;
extern M2C_UNK D_007451C0;
extern M2C_UNK D_007451E0;

/* Fills the names of the models and animations of both telephones when the program starts. */
void personalPhone_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00745180, &D_0071A2E0);
        Octaword_fromText(&D_007451A0, &D_0071A2F0);
        Octaword_fromText(&D_007451C0, &D_0071A308);
        Octaword_fromText(&D_007451E0, &D_0071A320);
    }
}
