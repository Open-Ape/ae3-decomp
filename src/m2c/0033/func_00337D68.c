#include "common.h"
#include "m2c_macros.h"

s32 func_002A1988();                                /* extern */
s32 func_00323B0C(s32);                             /* extern */
M2C_UNK func_00344534(void *, M2C_UNK);             /* extern */
M2C_UNK func_0059FCB0(void *);                      /* extern */

void func_00337D68(void *arg0) {
    void *temp_t6;

    func_00344534(M2C_FIELD(arg0, void **, 0x6C), 1);
    if (M2C_FIELD(arg0, s32 *, 0x80) != 0) {
        return;
    }
    temp_t6 = M2C_FIELD(arg0, void **, 0x6C);
    if (M2C_FIELD(temp_t6, u8 *, 0x43C) == 0) {
        return;
    }
    if (func_00323B0C(M2C_FIELD(temp_t6, s32 *, 4)) != 0) {
        return;
    }
    if (!(M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), f32 *, 0x838) >= 0.25f)) {
        return;
    }
    if (func_002A1988() != 0) {
        return;
    }
    func_0059FCB0(arg0);
}
