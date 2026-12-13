#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
s32 func_00362178();
void func_0039F684();
extern M2CBlk2 D_0071F400;

void func_0039F63C(void *arg0) {
    func_00362178(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_0071F400); bv_t; }));
    func_0039F684(arg0);
}
