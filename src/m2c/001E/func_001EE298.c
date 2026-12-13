#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;

void func_001EE298(M2C_UNK (***arg0)(void *, s128, s128), void *arg1) {
    ((void (*)()) (**arg0))(arg0, ({ M2CBlk2 bv_t = *(M2CBlk2 *)(arg1); bv_t; }));
}
