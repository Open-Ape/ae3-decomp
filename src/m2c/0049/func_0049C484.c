#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK strcpy(void *, s32);                 /* extern */
extern M2C_UNK D_006A5C28;
extern M2C_UNK D_006CD3D8;

void *func_0049C484(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x28);
    M2C_FIELD(temp_v0, M2C_UNK **, 4) = &D_006CD3D8;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006A5C28;
    strcpy(temp_v0 + 8, arg0 + 8);
    return temp_v0;
}
