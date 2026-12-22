#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s32))(M2C_UNK);               /* extern */
void **func_00221644();                             /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
extern s128 D_00708A80;

s32 func_0031765C(void) {
    s32 (***temp_v0)(M2C_UNK);
    void **temp_v0_2;

    temp_v0_2 = func_00221644();
    temp_v0 = M2C_FIELD(*temp_v0_2, s32 (***(**)(void **, s128))(M2C_UNK), 8)(temp_v0_2, D_00708A80);
    return (**temp_v0)(temp_v0) != 0xF;
}
