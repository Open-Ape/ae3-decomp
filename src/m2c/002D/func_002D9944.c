#include "common.h"
#include "m2c_macros.h"

s32 func_0035E404(M2C_UNK *);                       /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
M2C_UNK func_0035E678(s32, s32);                    /* extern */
f32 func_00367E20(s32, f32);                        /* extern */
extern void *D_00693D20;
extern s32 D_006981A8;
extern M2C_UNK D_006FD838;

void func_002D9944(void) {
    s32 temp_s1;
    s32 temp_v0;
    void *temp_s0;

    temp_s0 = D_00693D20;
    if (temp_s0 != NULL) {
        temp_s1 = M2C_FIELD(temp_s0, s32 *, 0x1DC);
        if (temp_s1 == -1) {
            temp_v0 = func_0035E404(&D_006FD838);
            M2C_FIELD(temp_s0, s32 *, 0x1DC) = temp_v0;
            if (temp_v0 != temp_s1) {
                func_0035E4AC(temp_v0);
                func_0035E678(M2C_FIELD(temp_s0, s32 *, 0x1DC), (s32) (func_00367E20(D_006981A8, 1.0f) * 100.0f));
            }
        }
    }
}
