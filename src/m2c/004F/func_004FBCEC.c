#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247D3C(M2C_UNK *, s128, s128, M2C_UNK, f32); /* extern */
extern u8 D_006354E0;
extern u8 D_006354EA;
extern s128 D_00649110;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

void func_004FBCEC(void *arg0) {
    s32 var_t6;

    var_t6 = 0;
    if (D_006354EA != 0) {
        var_t6 = D_006354E0 == 0;
    }
    if (var_t6 & 0xFF) {
        if (D_0072C6C8 == 0) {
            func_002478EC(&D_0072C6E0);
            D_0072C6C8 = 1;
        }
        func_00247D3C(&D_0072C6E0, M2C_FIELD(arg0, s128 *, 0x70), D_00649110, 0, M2C_FIELD(arg0, f32 *, 0x60));
    }
}
