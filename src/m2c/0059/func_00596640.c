#include "common.h"
#include "m2c_macros.h"

s32 func_0033F5BC(s32);                             /* extern */
M2C_UNK func_00596680(void *);                      /* extern */

void func_00596640(void *arg0) {
    if (func_0033F5BC(M2C_FIELD(arg0, s32 *, 0x20)) == 0) {
        func_00596680(arg0);
    }
}
