#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00518128(void *, M2C_UNK *);           /* extern */

void func_00271A4C(void **arg0) {
    void *temp_s0;

    temp_s0 = func_0041B800(0x70);
    func_00518128(temp_s0, func_002716BC());
    *arg0 = temp_s0;
}
