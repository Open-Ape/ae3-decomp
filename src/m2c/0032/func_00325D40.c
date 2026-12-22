#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
void *func_0033E5D8();                          /* extern */
M2C_UNK func_00343FB8();                      /* extern */

s32 func_00325D40(void *arg0) {
    s32 temp_v0;
    s32 var_t6;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    func_00343FB8(temp_s1);
    var_t6 = 0;
    if (M2C_FIELD(temp_s1, s32 *, 0x84C) == 0) {
        temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *), 0x1C)(arg0);
        var_t6 = temp_v0;
        if (temp_v0 == 0) {
            return func_0033E5D8(temp_s1);
        }
        return var_t6;
    }
    return var_t6;
}
