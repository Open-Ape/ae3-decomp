#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern void *D_00697154;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2158;

void func_0058B1B0(M2C_UNK **arg0) {
    *arg0 = &D_006B2158;
    if (D_00697154 != NULL) {
        M2C_FIELD(D_00697154, s8 *, 0x80) = 0;
    }
    *arg0 = &D_006B1BC0;
    func_00351358(arg0);
    func_0041A3B0(arg0);
}
