#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);
M2C_UNK Octaword_fromText();
extern void **(***D_0063D564)(M2C_UNK);
extern M2C_UNK D_006CE520;
extern M2C_UNK D_006CE530;
extern M2C_UNK D_006CE540;
extern M2C_UNK D_006CE550;
extern M2C_UNK D_00731F20;
extern M2C_UNK D_00731F40;
extern M2C_UNK D_00731F60;
extern M2C_UNK D_00731F80;

void func_00172354(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00731F20, &D_006CE520);
        Octaword_fromText(&D_00731F40, &D_006CE530);
        Octaword_fromText(&D_00731F60, &D_006CE540);
        Octaword_fromText(&D_00731F80, &D_006CE550);
    }
}
