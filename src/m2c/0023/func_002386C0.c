#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002852C0();                      /* extern */
M2C_UNK func_0042BE90();      /* extern */
extern M2C_UNK D_006E9A58;
extern s8 D_0072D3F0;
extern s32 D_00772580[];
extern s32 D_00772584;

void func_002386C0(void) {
    u8 sp[0x40];
    if (D_0072D3F0 == 0) {
        D_00772584 = -1;
        D_0072D3F0 = 1;
    }
    if (D_00772580[0] == 3) {
        if (D_00772580[18] < 0x1C20) {
            func_0042BE90(sp, &D_006E9A58, D_00772580[18]);
            func_002852C0(sp);
        }
        D_00772580[18]++;
    }
}
