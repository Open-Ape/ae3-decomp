#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
void func_00292470();
s32 func_00362178();
M2C_UNK func_0038BE60(M2C_UNK *, void (*)());
extern M2C_UNK D_00692010;
extern M2CBlk2 D_006EFF60;
extern s32 D_0073FDD0;

void func_00292988(void) {
    D_0073FDD0 = func_00362178(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_006EFF60); bv_t; }));
    func_0038BE60(&D_00692010, func_00292470);
}
