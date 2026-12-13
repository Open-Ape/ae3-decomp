#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
M2C_UNK func_002A1B24();

void func_00525284(s32 arg0, void *arg1) {
    func_002A1B24(({ M2CBlk2 bv_t = *(M2CBlk2 *)(arg1); bv_t; }));
}
