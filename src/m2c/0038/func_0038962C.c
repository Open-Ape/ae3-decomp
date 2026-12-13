#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
M2C_UNK func_002085B4();
extern M2CBlk2 D_0071DA90;

void func_0038962C(s32 arg0) {
    if (arg0 == 0) {
        func_002085B4(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_0071DA90); bv_t; }));
    }
}
