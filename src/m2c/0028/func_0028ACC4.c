#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00650C40;
extern M2C_UNK D_00650C60;
extern M2C_UNK D_00650C80;
extern M2C_UNK D_006EE710;
extern M2C_UNK D_006EE730;
extern M2C_UNK D_006EE750;

void func_0028ACC4(s32 arg0, s32 arg1) {
    typedef struct { s128 data[2]; } Pair;
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        *(Pair *)&D_00650C40 = *(Pair *)&D_006EE710;
        *(Pair *)&D_00650C60 = *(Pair *)&D_006EE730;
        *(Pair *)&D_00650C80 = *(Pair *)&D_006EE750;
    }
}
