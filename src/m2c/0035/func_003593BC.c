#include "common.h"
#include "m2c_macros.h"

void func_003593BC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 4)(arg0);
    }
}
