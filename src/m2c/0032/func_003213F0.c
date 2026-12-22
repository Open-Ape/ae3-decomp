#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */

void func_003213F0(void **arg0) {
    s32 (***temp_v0)(M2C_UNK);

    temp_v0 = func_0032161C();
    M2C_FIELD(*arg0, void (**)(void **, s32), 0xC)(arg0, (**temp_v0)(temp_v0));
}
