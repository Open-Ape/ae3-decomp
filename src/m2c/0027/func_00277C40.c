#include "common.h"
#include "m2c_macros.h"

s32 func_00256444(s32 *, const void *);                    /* extern */
void *func_00268AA4(char *);                             /* extern */

s32 func_00277C40(void *arg0, const void *arg1) {
    return func_00256444(func_00268AA4(M2C_FIELD(arg0, char **, 0x1C)), arg1);
}
