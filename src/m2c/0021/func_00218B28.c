#include "common.h"
#include "m2c_macros.h"

void func_0035AB88(void *, void *);           /* extern */
s32 func_003736AC(void *, s32, s32);                /* extern */
M2C_UNK *func_003E5C70();                    /* extern */
s32 func_003E5DB0();                    /* extern */
void func_003E61B8(s32, s32);                    /* extern */

s32 func_00218B28(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    func_0035AB88(sp, func_003E5C70(arg0, 1));
    temp_s1 = func_003E5DB0(arg0, 2);
    func_003E61B8(arg0, func_003736AC(sp, temp_s1, func_003E5DB0(arg0, 3)));
    return 1;
}
