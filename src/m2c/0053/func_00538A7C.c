#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_00538A7C(void **arg0) {
    s32 i;
    void *p;

    for (i = 0; i < 7; i++) {
        func_0038D4FC(arg0[i]);
        p = arg0[i];
        if (p != NULL) {
            func_0038D4FC(p);
            func_0041A3B0(p);
        }
    }
}
