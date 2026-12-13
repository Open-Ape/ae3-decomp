#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();        /* extern */
M2C_UNK func_00104470();             /* extern */
s32 func_00477624();                          /* extern */




void func_004773B8(void *arg0) {
    s32 temp_a1;
    s32 var_a1;
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {                               /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        if (func_00477624(arg0) != 0) {
            func_00104470(arg0, 1);
            return;
        }
        return;
    case 2:                                         /* switch 1 */
        temp_a1 = M2C_FIELD(arg0, s32 *, 0x5C);
        switch (temp_a1) {                          /* switch 2 */
        case 1:                                     /* switch 2 */
        case 3:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
            var_a1 = temp_a1 + 1;
            break;
        case 2:                                     /* switch 2 */
            var_a1 = 5;
            if (!((0.5f) < M2C_FIELD(arg0, f32 *, 0x148))) {
                var_a1 = 3;
            }
            break;
        case 5:                                     /* switch 2 */
            var_a1 = 1;
            if (!((0.25f) < M2C_FIELD(arg0, f32 *, 0x148))) {
                var_a1 = 6;
            }
            break;
        case 6:
        default:                                    /* switch 2 */
            var_a1 = 1;
            break;
        }
        func_001043E8(arg0, var_a1, 1);
        return;
    case 1:                                         /* switch 1 */
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (2.0f);
        break;
    }
}
