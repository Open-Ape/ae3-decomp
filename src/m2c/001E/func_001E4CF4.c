#include "common.h"
#include "m2c_macros.h"

s32 func_001E1FE4(s32, M2C_UNK *);                  /* extern */
M2C_UNK strcpy(s32, s32);                    /* extern */
s32 strlen(s32);                             /* extern */
extern M2C_UNK D_006DB880;

void func_001E4CF4(void *arg0, s32 arg1) {
#ifdef VERSION_SCPS_15096
    const int stringOffset = 0xAC;
#else
    const int stringOffset = 0xB8;
#endif
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(temp_s2, s32 *, stringOffset) = func_001E1FE4(strlen(arg1) + 4, &D_006DB880);
    strcpy(M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, stringOffset), arg1);
}
