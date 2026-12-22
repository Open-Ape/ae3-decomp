#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362CD4();                         /* extern */
M2C_UNK func_00362D64();                   /* extern */
extern u8 D_006354FB;
extern M2C_UNK *D_006477E8;

void func_00203D90(void) {
    void *state;
    if (D_006354FB != 0) return;
    state = D_006477E8;
    if (M2C_FIELD(state, s32 *, 4) == 7) {
        if (M2C_FIELD(state, s32 *, 0) == 0) {
            func_00362CD4(M2C_FIELD(state, s32 *, 0x38));
        }
        state = D_006477E8;
        if (M2C_FIELD(state, s32 *, 0) != 1) {
            func_00362D64(M2C_FIELD(state, s32 *, 0x40));
        }
        M2C_FIELD(D_006477E8, s32 *, 4) = 6;
    }
}
