#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                  /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                     /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern s32 D_00693C80;
extern M2C_UNK **D_00693C84;
extern s32 D_00693C88;
extern s32 D_00693C8C;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B0720;
extern M2C_UNK D_006FB810;

void func_0054B2C0(M2C_UNK **arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s3;
    M2C_UNK **var_s1;
    s32 temp_s0;

    *arg0 = &D_006B0720;
    var_s1 = D_00693C84;
    if (D_00693C84 != NULL) {
        do {
            temp_s3 = M2C_FIELD(var_s1, M2C_UNK ***, 0xE0);
            if (var_s1 != NULL) {
                if (M2C_FIELD(var_s1, s32 *, 0xC8) != 0) {
                    temp_s0 = func_00281870();
                    func_0035AB88(sp, &D_006FB810);
                    func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(var_s1, s32 *, 0xC8));
                }
                func_00165220((u8 *)var_s1 + 0x40);
                func_0041A3B0(var_s1);
            }
            var_s1 = temp_s3;
        } while (temp_s3 != NULL);
    }
    D_00693C80 = 0;
    D_00693C84 = NULL;
    D_00693C88 = 0;
    D_00693C8C = 0;
    *arg0 = &D_006A2E98;
    func_0041A3B0(arg0);
}
