#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;

void func_001E2384(void **arg0, void *arg1) {
    ((void (*)()) M2C_FIELD(*arg0, M2C_UNK (**)(void *, s128, s128), 4))(arg0, ({ M2CBlk2 bv_t = *(M2CBlk2 *)(arg1); bv_t; }));
}
