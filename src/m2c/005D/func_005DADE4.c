#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378D5C(void *);                      /* extern */

void func_005DADE4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) + 1);
    func_00378D5C(arg0 + 0x44);
}
