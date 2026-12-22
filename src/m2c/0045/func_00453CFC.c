#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00111C04();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A3DA8;

void func_00453CFC(M2C_UNK **arg0) {
    *arg0 = &D_006A3DA8;
    func_00111C04(arg0);
    func_0041A3B0(arg0);
}
