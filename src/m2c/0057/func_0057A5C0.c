#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031522C(s32);                         /* extern */

void func_0057A5C0(void *arg0) {
    void **temp_t7;

    func_0031522C(arg0 + 0x20);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
