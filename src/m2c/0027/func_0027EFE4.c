#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027EF20(void **, s32);                /* extern */
M2C_UNK func_0027EF34(void **, s32);                /* extern */
void **func_0041B800(M2C_UNK);                      /* extern */

void func_0027EFE4(void *arg0, s32 arg1) {
    void **temp_v0;

    if (M2C_FIELD(arg0, void ***, 0x4C) == NULL) {
        temp_v0 = func_0041B800(0x20);
        func_0027EF20(temp_v0, arg1);
        M2C_FIELD(arg0, void ***, 0x4C) = temp_v0;
    }
    func_0027EF34(M2C_FIELD(arg0, void ***, 0x4C), arg1);
}
