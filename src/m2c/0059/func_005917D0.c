#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023CF94(void *);                      /* extern */
M2C_UNK func_0033AAEC(void *);                         /* extern */

void func_005917D0(void *arg0) {
    void *var_s1;
    void *temp_a0;
    void *temp_a0_2;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg0 + 0x80;
    temp_a0 = M2C_FIELD(*M2C_FIELD(arg0, void ***, 4), void **, 0xFC);
    if (M2C_FIELD(temp_a0, s32 *, 0x140) != 0) {
        func_0023CF94(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x80), void **, 0xFC);
    if (M2C_FIELD(temp_a0_2, s32 *, 0x140) != 0) {
        func_0023CF94(temp_a0_2);
    }
    func_0033AAEC(var_s1);
}
