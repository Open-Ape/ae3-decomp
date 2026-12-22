#include "common.h"
#include "m2c_macros.h"

s32 func_00276380();         /* extern */
s32 func_002764AC();                          /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0035AB88();                /* extern */

void func_001A6E6C(void *arg0, void *arg1, s8 *arg2) {
    u8 sp[0x20];
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_t6;

    M2C_FIELD(arg0, void **, 0) = arg1;
    func_0035AB88(sp, arg2);
    temp_v0 = func_00276380(arg1, sp, 0);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, void **, 0) = NULL;
    } else {
        M2C_FIELD(arg0, s8 *, 8) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        temp_v0_2 = func_002764AC(arg1);
        M2C_FIELD(arg0, s32 *, 0x54) = 0;
        M2C_FIELD(arg0, s32 *, 0x50) = 0;
        temp_t6 = (M2C_FIELD(arg0, s32 *, 4) << 6) + temp_v0_2;
        M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
    }
}
