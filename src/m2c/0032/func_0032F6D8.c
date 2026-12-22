#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0032FFA8();                         /* extern */
M2C_UNK func_0033C498();                      /* extern */
M2C_UNK func_00354874();                   /* extern */
void func_0032F744();                     /* static */

void func_0032F6D8(void *arg0) {
    void *temp_s0;

    func_0032FFA8(M2C_FIELD(arg0, s32 *, 0x38));
    func_0032F744(arg0);
    if (M2C_FIELD(arg0, u8 *, 0x44) != 0) {
        temp_s0 = M2C_FIELD(arg0, void **, 0x34);
        func_0033C498(temp_s0);
        func_00354874(M2C_FIELD(temp_s0, s32 *, 8), M2C_FIELD(M2C_FIELD(arg0, void **, 4), s128 *, 0x780));
    }
}
