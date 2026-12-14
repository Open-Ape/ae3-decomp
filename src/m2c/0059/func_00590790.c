#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(M2C_UNK **);                         /* extern */
M2C_UNK func_00329374(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0034CB08(M2C_UNK **);                  /* extern */
extern f32 D_00635484;
extern void *D_00697158;
extern M2C_UNK D_006B22C0;

void func_00590790(M2C_UNK **arg0) {
    *arg0 = &D_006B22C0;
    if (D_00697158 != NULL) {
        M2C_FIELD(D_00697158, _Bool *, 0x132) = 0;
        M2C_FIELD(D_00697158, s32 *, 0x134) = (s32) (D_00635484 * 1.4999989f * 0.016666666f);
        func_00329374(D_00697158, 0, 0);
    }
    func_0034CB08(arg0);
    _ZdlPv(arg0);
}
