#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049C148();                     /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00627FC0();              /* extern */

void func_004C981C(void *arg0) {
    u8 sp[0x10];
    s32 temp_t5;
    void *temp_t6;

    void **p = (void **)((u8 *)arg0 + 4);
    temp_t6 = *p;
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0(temp_t6 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(p);
}
