#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F7F58(s32);                         /* extern */
s32 *func_00403410(s32);                            /* extern */
s32 func_004034D0(M2C_UNK, M2C_UNK *);              /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_003FD9A0();                                /* static */
extern M2C_UNK D_0072C480;

s32 func_003F7E90(void) {
    s32 *temp_s0;
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = DIntr();
    temp_v0 = func_004034D0(0x9B4, &D_0072C480);
    temp_s0 = func_00403410(temp_v0);
    M2C_FIELD(temp_s0, s32 *, 4) = func_003FD9A0();
    func_003F7F58(temp_v0);
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
    return temp_v0;
}
