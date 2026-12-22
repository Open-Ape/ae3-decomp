#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_006971A8[];
extern M2C_UNK D_0070DFD0;

M2C_UNK *func_00332708(u32 arg0) {
    if (arg0 < 0xCU) {
        goto block_2;
    }
    return &D_0070DFD0;
block_2:
    return D_006971A8[arg0];
}
