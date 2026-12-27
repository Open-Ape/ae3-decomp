#include "common.h"
#include "m2c_macros.h"

M2C_UNK _setlocale_r(void *, s32, s32);
extern void *_impure_ptr;

void * setlocale(s32 arg0, s32 arg1) {
    return _setlocale_r(_impure_ptr, arg0, arg1);
}
