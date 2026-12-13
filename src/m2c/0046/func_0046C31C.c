#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0046C3A0();                      /* extern */
M2C_UNK func_0046C578();                            /* extern */
M2C_UNK func_0046C640();                            /* extern */
M2C_UNK func_0046C708();                            /* extern */
M2C_UNK func_0046C7CC();                            /* extern */

void func_0046C31C(void *arg0) {
    u32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, u32 *, 0x58);
    switch (temp_t6) {
    case 0:
    case 2:
    case 4:
        break;
    case 1:
        func_0046C578();
        break;
    case 3:
        func_0046C640();
        break;
    case 5:
        func_0046C708();
        break;
    case 6:
        func_0046C7CC();
        break;
    }
    func_0046C3A0(arg0);
}
