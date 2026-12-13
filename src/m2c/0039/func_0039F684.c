#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
s32 func_00362178();
M2C_UNK func_003622A8();
extern M2CBlk2 D_0071F420;

void func_0039F684(void *arg0) {
    func_003622A8(M2C_FIELD(arg0, s32 *, 0xD70), 1);
    M2C_FIELD(arg0, s32 *, 0xD70) = func_00362178(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_0071F420); bv_t; }));
}
