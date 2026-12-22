#include "common.h"
#include "m2c_macros.h"

s32 memcmp(void *, void *, s32);                     /* extern */
extern M2C_UNK D_007201D8;

s32 func_003A7B88(void *arg0) {
    return (memcmp(arg0, &D_007201D8, 8) == 0) ? 0 : 3;
}
