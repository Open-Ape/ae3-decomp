#include "common.h"
#include "m2c_macros.h"

s32 *func_0026A854();                               /* extern */
M2C_UNK func_0026A8DC();                  /* extern */

void func_0026AF80(s32 arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = arg1 & 0xFF;
    func_0026A8DC(func_0026A854(arg0), var_s0);
}
