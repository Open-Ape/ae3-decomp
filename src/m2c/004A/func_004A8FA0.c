#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018360C(void *);                      /* extern */

void func_004A8FA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x150) != 0) {
        M2C_FIELD(arg0, u8 *, 0x150) = 0U;
    }
    func_0018360C(arg0 + 0x60);
}
