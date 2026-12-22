#include "common.h"
#include "m2c_macros.h"

M2C_UNK _setlocale_r(void *, s32, s32);            /* extern */
extern void *D_006A1300;

void * func_0042A520(s32 arg0, s32 arg1) {
    return _setlocale_r(D_006A1300, arg0, arg1);
}
