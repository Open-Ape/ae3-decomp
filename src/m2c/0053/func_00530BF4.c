#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B46E4(s32, s32);                    /* extern */
M2C_UNK func_002B472C(s32, s32);                    /* extern */
extern s32 D_006B0160[];

/* Update the six entries using the selected index at offset 0x70. */
void func_00530BF4(void *menu) {
    s32 i;

    if (M2C_FIELD(menu, u8 *, 0) != 0) {
        i = 0;
        do {
            if (i == M2C_FIELD(menu, s32 *, 0x70)) {
                register s32 *base asm("t6") = D_006B0160;
                func_002B472C(M2C_FIELD(menu, s32 *, 0xC), base[i]);
            } else {
                register s32 *base asm("t6") = D_006B0160;
                func_002B46E4(M2C_FIELD(menu, s32 *, 0xC), base[i]);
            }
            i += 1;
        } while (i < 6);
    }
}
