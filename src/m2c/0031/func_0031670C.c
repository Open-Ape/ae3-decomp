#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                         /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */

void func_0031670C(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        goto block_3;
    }
    func_0020B3B8(temp_s0 + 0x14);
    func_0041A3B0(temp_s0);
    return;
block_3:
    return;
}
