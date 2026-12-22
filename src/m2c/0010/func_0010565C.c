#include "common.h"
#include "m2c_macros.h"

s32 func_001C4FA0();                                /* extern */
s32 func_001C561C();                                /* extern */
s32 func_001C5D7C();                                /* extern */
s32 func_00246F88();                  /* extern */
extern M2C_UNK (**D_0062E984)();
extern s32 D_00630238;
extern s32 D_0063023C;
extern s32 D_00630240;
extern s32 D_00630244;
extern M2C_UNK D_006B9870;
extern M2C_UNK D_006B9888;
extern M2C_UNK D_006B98A0;
extern M2C_UNK D_006B98B0;
extern s8 D_0072DBE0;

void func_0010565C(void) {
    D_00630238 = func_00246F88(&D_006B9870, func_001C4FA0());
    D_0063023C = func_00246F88(&D_006B9888, func_001C5D7C());
    D_00630240 = func_00246F88(&D_006B98A0, func_001C561C());
    D_00630244 = func_00246F88(&D_006B98B0, func_001C561C());
    D_0072DBE0 = 0;
}
