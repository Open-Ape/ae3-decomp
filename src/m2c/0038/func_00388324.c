#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A8A74(s32);                         /* extern */
M2C_UNK func_003880E4(void *);                      /* extern */

void func_00388324(void *arg0) {
    func_002A8A74(arg0 + 0x10);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    func_003880E4(arg0);
}
