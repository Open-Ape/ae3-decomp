#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_005AFF24();                      /* extern */
M2C_UNK func_005B0038();                      /* extern */
extern void *D_00697238;

void func_00346CF4(void) {
    void *temp_s0;

    temp_s0 = D_00697238;
    if (temp_s0 != NULL) {
        func_005AFF24(temp_s0);
        func_005B0038(temp_s0 + 0xC);
        func_0041A3B0(temp_s0);
    }
    D_00697238 = NULL;
}
