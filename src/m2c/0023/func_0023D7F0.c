#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);  /* extern */
M2C_UNK func_0036EDE8(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006EA270;
extern M2C_UNK D_006EA298;

void func_0023D7F0(void *arg0) {
    M2C_UNK *temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0x18);
    if (temp_t7 != NULL) {
        func_0036EDE8(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x18) = func_0036EDAC(M2C_FIELD(arg0, s32 *, 4) << 6, &D_006EA298, &D_006EA270);
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
}
