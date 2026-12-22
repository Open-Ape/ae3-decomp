#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003831B8();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */

void func_00383170(M2C_UNK **arg0) {
    M2C_UNK *temp_t7;

    func_003831B8();
    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
    }
}
