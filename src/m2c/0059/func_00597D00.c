#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(M2C_UNK **);                         /* extern */
M2C_UNK func_00325A74();                            /* extern */
extern void *D_006971D8;
extern M2C_UNK D_006B2BC8;

void func_00597D00(M2C_UNK **arg0) {
    *arg0 = &D_006B2BC8;
    if (D_006971D8 != NULL) {
        M2C_FIELD(D_006971D8, s32 *, 0xDC) = 0;
        M2C_FIELD(D_006971D8, f32 *, 0xE0) = 0.6f;
    }
    func_00325A74(arg0);
    _ZdlPv(arg0);
}
