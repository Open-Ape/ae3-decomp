/* matching device: folder options -Os -G0 -fno-schedule-insns */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void *_Znwj(u32);
void func_00371290();

void func_00518344(void **arg0, void *arg1) {
    s32 var_t7;
    void **var_s1;
    void *temp_t5;
    void *temp_v0;

    var_s1 = arg0;
loop_1:
    temp_t5 = *var_s1;
    if (temp_t5 == NULL) {
        temp_v0 = _Znwj(0x30);
        func_00371290(temp_v0);
        *var_s1 = temp_v0;
        M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
        M2C_FIELD(arg0, void **, 0x40) = temp_v0;
        M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    } else {
        var_t7 = 0 & 0xFF;
        if (EQ128((s128) M2C_FIELD(temp_t5, s128 *, 0x10), (s128) M2C_FIELD(arg1, s128 *, 0)) != 0) {
            var_t7 = (EQ128((s128) M2C_FIELD(temp_t5, s128 *, 0x20), (s128) M2C_FIELD(arg1, s128 *, 0x10)) != 0) & 0xFF;
        }
        ++var_s1;
        if ((u8)var_t7 != 0) {
            M2C_FIELD(arg0, void **, 0x40) = temp_t5;
        } else {
            goto loop_1;
        }
    }
}
