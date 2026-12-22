#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8(M2C_UNK *);                   /* extern */

void func_00572ECC(M2C_UNK **arg0) {
    M2C_UNK *temp_t7;
    M2C_UNK *temp_t7_2;
    M2C_UNK *temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0);
    if (temp_t7 != NULL) {
        func_0041A3D8(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_t7_2 != NULL) {
        func_0041A3D8(temp_t7_2);
    }
    temp_t7_3 = M2C_FIELD(arg0, M2C_UNK **, 0x10);
    if (temp_t7_3 != NULL) {
        func_0041A3D8(temp_t7_3);
    }
}
