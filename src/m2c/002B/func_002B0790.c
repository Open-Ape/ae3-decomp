#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */

void func_002B0790(void *arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;

    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0x30));
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x30);
    if (temp_s0 != NULL) {
        func_0038D4FC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK **, 0xC));
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    if (temp_s0_2 != NULL) {
        func_0038D4FC(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
}
