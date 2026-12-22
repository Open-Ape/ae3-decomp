#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025328C(void **, s32);                /* extern */
s32 *func_0050BDDC(void *, const void *);                         /* extern */

void func_00253324(void **arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;

    temp_v0 = func_0050BDDC(*arg0, arg1);
    if (temp_v0 == NULL) {
        return;
    }
    if ((arg2 == 0) || (arg2 == M2C_FIELD(M2C_FIELD(temp_v0, void **, 4), s32 *, 0x28))) {
        func_0025328C(arg0, M2C_FIELD(temp_v0, s32 *, 0));
    }
}
