#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00248674(s32, s32);                    /* extern */
M2C_UNK func_00506264(void *, void *, u128, int);                         /* extern */
extern s32 D_00649394;

void func_00247C1C(s32 *arg0, void *matrix, s128 color, s32 arg3) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        func_00506264(temp_s0, matrix, color, arg3);
    }
    func_00248674(*arg0, temp_s0);
}
