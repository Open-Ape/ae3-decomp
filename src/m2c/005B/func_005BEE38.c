#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0037D6B8(void *);                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B43A0;

void func_005BEE38(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B43A0;
    func_0020B944(M2C_FIELD(arg0, s32 *, 0xA8));
    func_0037D6B8(arg0 + 0xAC);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
