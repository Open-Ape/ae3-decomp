#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010B334(void *);                            /* extern */
s32 func_0035E404(s32);                             /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
M2C_UNK func_0035E678(s32, s32);                    /* extern */
f32 func_00367C60(s32, f32);                        /* extern */
extern s32 D_006981A8;

void func_0010B2AC(void *arg0, s32 arg1) {
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 4) = 0;
    if (M2C_FIELD(arg0, s32 *, 0) >= 0) {
        func_0010B334(arg0);
    }
    temp_v0 = func_0035E404(arg1);
    M2C_FIELD(arg0, s32 *, 0) = temp_v0;
    func_0035E4AC(temp_v0);
    func_0035E678(M2C_FIELD(arg0, s32 *, 0), (s32) (func_00367C60(D_006981A8, 1.0f) * 100.0f));
}
