#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C(s32, s32);                    /* extern */
void func_001AC6E0(void *arg0, s32 arg1);           /* static */

void func_001A8C28(void *arg0, s32 arg1) {
    s32 temp_s1;

    temp_s1 = arg1 & 0xFF;
    func_0027651C(M2C_FIELD(arg0, s32 *, 0x38), temp_s1);
    func_001AC6E0(arg0 + 0x18E0, temp_s1);
    func_001AC6E0(arg0 + 0x1990, temp_s1);
}
