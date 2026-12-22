#include "common.h"
#include "demo_disc.h"
#include "m2c_macros.h"

M2C_UNK func_0029B120();                            /* extern */

void func_0052BDEC(void **arg0) {
    func_0029B120(arg0);
    if (!isDemo()) {
        M2C_FIELD(*arg0, void (**)(void **), 0x14)(arg0);
    }
}
