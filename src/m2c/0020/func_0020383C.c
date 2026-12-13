#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00202DE8(f32, f32);                    /* extern */
extern u8 D_006354FB;
extern void *D_006477E8;

void func_0020383C(void) {
    if (D_006354FB == 0) {
        if (M2C_FIELD(D_006477E8, s32 *, 4) == 1) {
            func_00202DE8(0.4f, 0.33f);
            M2C_FIELD(D_006477E8, s32 *, 4) = 3;
        }
    }
}
