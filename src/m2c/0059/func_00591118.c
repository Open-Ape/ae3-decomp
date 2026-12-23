#include "common.h"
#include "m2c_macros.h"
s32 func_0059123C();
s32 func_00591324();

s32 func_00591118(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x38);
    (*M2C_FIELD(temp_a0, void (***)(void *), 0x40))(temp_a0 + 0x40);
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s32 *, 0xA4) > 0) {
        func_00591324(arg0);
    }
    return func_0059123C(arg0);
}
