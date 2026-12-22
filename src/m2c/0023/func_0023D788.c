#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);  /* extern */
M2C_UNK func_003AEEA8(s32, M2C_UNK *);              /* extern */
extern M2C_UNK D_006EA220;
extern M2C_UNK D_006EA258;

void func_0023D788(void *arg0) {
    M2C_UNK *temp_v0;

    if (M2C_FIELD(arg0, M2C_UNK **, 0x14) == NULL) {
        temp_v0 = func_0036EDAC(M2C_FIELD(arg0, s32 *, 4) << 6, &D_006EA258, &D_006EA220);
        M2C_FIELD(arg0, M2C_UNK **, 0x14) = temp_v0;
        func_003AEEA8(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0), void **, 0x13C), s32 *, 4), temp_v0);
    }
}
