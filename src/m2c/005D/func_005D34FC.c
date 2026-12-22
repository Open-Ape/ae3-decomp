#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00372E74();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B4BC8;
extern M2C_UNK D_006B4BF8;

void func_005D34FC(M2C_UNK **arg0) {
    *arg0 = &D_006B4BF8;
    func_00372E74(arg0);
    *arg0 = &D_006B4BC8;
    func_0041A3B0(arg0);
}
