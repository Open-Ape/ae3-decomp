#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E678(s32, s32);                    /* extern */
M2C_UNK func_00362D64(s32);                         /* extern */
f32 func_003679A4(s32, f32);                        /* extern */
M2C_UNK func_00368388(void);                            /* extern */
extern u8 D_006354FB;
extern void *D_006477E8;
extern s32 D_006981A8;

void func_00203B60(void) {
    s32 var_t6;
    void *var_s0;

    if (D_006354FB == 0) {
        var_s0 = D_006477E8;
        if (M2C_FIELD(var_s0, s32 *, 4) == 6) {
            var_t6 = M2C_FIELD(var_s0, s32 *, 0);
            if (var_t6 != 1) {
                func_00362D64(M2C_FIELD(var_s0, s32 *, 0x40));
                func_00368388();
                M2C_FIELD(var_s0, s32 *, 0x40) = 0;
                var_s0 = D_006477E8;
                var_t6 = M2C_FIELD(var_s0, s32 *, 0);
            }
            if (var_t6 == 0) {
                func_00362D64(M2C_FIELD(var_s0, s32 *, 0x38));
            } else if (var_t6 == 2) {
                if (M2C_FIELD(var_s0, s32 *, 0x48) >= 0) {
                    func_0035E678(M2C_FIELD(var_s0, s32 *, 0x48), (s32) (func_003679A4(D_006981A8, 1.0f) * 100.0f));
                }
            }
            M2C_FIELD(D_006477E8, s32 *, 4) = 5;
        }
    }
}
