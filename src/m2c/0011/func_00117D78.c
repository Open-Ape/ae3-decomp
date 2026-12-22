#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002782E0();                      /* extern */
M2C_UNK func_00278550();                      /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */

void func_00117D78(void *arg0) {
    s32 var_s1;
    void *temp_t7;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 4;
loop_1:
    temp_t7 = M2C_FIELD(var_s0, void **, 0xC);
    if (temp_t7 == NULL) {
        goto block_3;
    }
    func_002782E0(temp_t7);
    func_00278550(M2C_FIELD(var_s0, void **, 0xC));
block_3:
    var_s1 -= 1;
    var_s0 += 0x10;
    if (var_s1 >= 0) {
        goto loop_1;
    }
    return;
}
