#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018BA18(void *);                      /* extern */

void func_004A9084(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
        M2C_FIELD(arg0, u8 *, 0x60) = 0U;
    }
    func_0018BA18(arg0 + 0x58);
}
