#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004DD580(s32);                         /* extern */
extern u8 D_00635548;

void func_004DD194(void *arg0) {
    if (D_00635548 == 0) {
        func_004DD580(M2C_FIELD(arg0, s32 *, 4));
    }
}
