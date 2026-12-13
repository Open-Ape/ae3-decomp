#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003AF428(void *);                         /* extern */

void func_0027C4E0(s32 arg0, void *arg1) {
    s128 temp_t7;

    temp_t7 = m2c_ee_ppacw_bits(0x3F800000, 0x3F800000);
    M2C_FIELD(arg1, s128 *, 0x10) = m2c_ee_ppacw(temp_t7, temp_t7);
    func_003AF428(arg1 + 0x330);
    M2C_FIELD(arg1, s128 *, 0x330) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
}
