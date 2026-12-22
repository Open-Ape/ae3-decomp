#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002BD1D4();                /* extern */
M2C_UNK func_002BD1FC();                /* extern */

void func_002BFE44(void *arg0, s128 *arg1) {
    func_002BD1D4(arg1, M2C_FIELD(arg0, s128 *, 0));
    func_002BD1FC(arg1, M2C_FIELD(arg0, s128 *, 0x10));
}
