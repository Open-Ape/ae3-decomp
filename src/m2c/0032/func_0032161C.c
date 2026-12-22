#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s32))(M2C_UNK);               /* extern */
void **func_0020BAE8();                       /* extern */
s128 *func_00221728();                              /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
extern s128 D_007095D0;

void **func_0032161C(void) {
    void **temp_v0;

    temp_v0 = func_0020BAE8(func_00221728());
    return M2C_FIELD(*temp_v0, void **(**)(void **, s128), 0x18)(temp_v0, D_007095D0);
}
