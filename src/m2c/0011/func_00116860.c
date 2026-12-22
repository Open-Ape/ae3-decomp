#include "common.h"
#include "m2c_macros.h"

void (**func_00498AB8(M2C_UNK))();                  /* extern */
void func_001168A8();        /* static */

void func_00116860(M2C_UNK *arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_001168A8(arg0, i);
    }
}
