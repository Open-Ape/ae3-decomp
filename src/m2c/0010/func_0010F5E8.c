#include "common.h"
#include "m2c_macros.h"

s32 func_0010F378(void *, s32);                     /* extern */
void *(***func_0015DCDC(s32, s32))(M2C_UNK);        /* extern */
typedef struct { s32 w[4]; } Ret10F;
Ret10F func_0010F634(void *, s32); /* static */

Ret10F func_0010F5E8(void *arg1, s32 arg2) {
    return func_0010F634(arg1, func_0010F378(arg1, arg2));
}
