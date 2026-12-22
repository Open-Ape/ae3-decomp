#include "common.h"
#include "m2c_macros.h"

s32 func_0041AB00(M2C_UNK *, M2C_UNK *);            /* extern */
extern s32 D_0069E688;
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();
extern M2C_UNK D_007696C0;
extern M2C_UNK func_0041A770;

void func_0041A830(void) {
    D_0069E688 = func_0041AB00(&D_007696C0, &func_0041A770) == 0;
}
