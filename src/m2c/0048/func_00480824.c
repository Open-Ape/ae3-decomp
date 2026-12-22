#include "common.h"
#include "m2c_macros.h"

s128 func_001063BC(s128);                           /* extern */
M2C_UNK func_0010E974(s32);                         /* extern */
M2C_UNK func_0048097C(M2C_UNK **);                  /* extern */
void func_00480D64(M2C_UNK **arg0);                 /* static */
extern u8 D_006310C4;

void func_00480824(M2C_UNK **arg0) {
    s32 temp_t6;
    s32 temp_t7;

    if (D_006310C4 == 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x124);
        if (temp_t7 != 0) {
            func_0010E974(temp_t7);
        }
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x58);
        if (temp_t6 != 2) {
            if (temp_t6 < 3) {
                if (temp_t6 == 1) {
                    func_0048097C(arg0);
                }
            }
        } else {
            func_00480D64(arg0);
        }
        M2C_FIELD(arg0, s128 *, 0x100) = func_001063BC(M2C_FIELD(arg0, s128 *, 0xF0));
    }
}
