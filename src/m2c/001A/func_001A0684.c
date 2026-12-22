#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00180668();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_001A0684(void *arg0) {
    s32 var_s1;
    void **temp_a0;
    void *temp_a0_2;

    var_s1 = 0;
    temp_a0 = M2C_FIELD(arg0, void ***, 0x608);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x608);
loop_1:
    temp_a0_2 = arg0 + (var_s1 * 0x1E0);
    var_s1 += 1;
    func_00180668(temp_a0_2 + 0xBE0);
    if (var_s1 < 0x13) {
        goto loop_1;
    }
    return 0;
}
