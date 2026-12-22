#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00378100();         /* extern */
M2C_UNK func_003781D0();         /* extern */
M2C_UNK ***func_0041B800();            /* extern */
extern f32 D_00635488;
extern M2C_UNK (*D_006B67F8)(void *, s128 *);
extern M2C_UNK (*D_006B6810)(void *, s128 *);
extern M2C_UNK *D_006B6A00;
extern M2C_UNK D_0071BE30;

void func_00607F30(void *arg0) {
    u8 sp[0x20];
    M2C_UNK ***temp_s0;
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x40) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x40) = temp_f0;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0xE8) < temp_f0) {
        temp_s0 = func_0041B800(0x40);
        func_0035AB88(sp, &D_0071BE30);
        func_00378100(temp_s0, sp);
        *temp_s0 = &D_006B6A00;
        func_003781D0(arg0, temp_s0);
    }
}
