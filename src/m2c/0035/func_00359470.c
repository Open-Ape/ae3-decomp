#include "common.h"
#include "m2c_macros.h"

void func_00359470(void *arg0, const void *text) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *, const void *), 0x14)(arg0, text);
    }
}
