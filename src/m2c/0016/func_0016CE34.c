#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_001657F8(M2C_UNK);                   /* extern */
M2C_UNK func_001664B8(M2C_UNK **, s32);             /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006A6128;

M2C_UNK **func_0016CE34(s32 arg0, s32 arg1) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_v0;

    temp_v0 = func_001657F8(0x140);
    if (temp_v0 != NULL) {
        func_001664B8(temp_v0, arg1);
        var_v0 = temp_v0;
        *temp_v0 = &D_006A6128;
    } else {
        var_v0 = NULL;
    }
    return var_v0;
}
