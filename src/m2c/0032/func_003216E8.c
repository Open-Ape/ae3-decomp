#include "common.h"
#include "m2c_macros.h"

void **func_0020BAE8();                    /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern M2C_UNK D_00697010;
extern s128 D_007095E0;

void **func_003216E8(void) {
    void **temp_v0;

    temp_v0 = func_0020BAE8(&D_00697010);
    return M2C_FIELD(*temp_v0, void **(**)(void **, s128), 0x18)(temp_v0, D_007095E0);
}
