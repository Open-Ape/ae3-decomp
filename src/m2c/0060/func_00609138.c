#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_00378100();           /* extern */
M2C_UNK func_003781D0();              /* extern */
void *func_0041B800();                       /* extern */
extern M2C_UNK D_006B69C8;
extern M2C_UNK D_0071BE20;

void func_00609138(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0xE5) != 0) {
        temp_s0 = func_0041B800(0x50);
        func_0035AB88(sp, &D_0071BE20);
        func_00378100(temp_s0, sp);
        M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B69C8;
        func_003781D0(arg0, temp_s0);
    }
}
