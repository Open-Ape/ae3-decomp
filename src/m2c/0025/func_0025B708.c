#include "common.h"
#include "m2c_macros.h"

void **func_0025B66C(void *);                       /* extern */
M2C_UNK func_0050CB78(u8 *, const u8 *);                      /* extern */

void * func_0025B708(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x214) = 1;
    func_0050CB78(arg0 + 0x220, arg1);
    M2C_FIELD(arg0, void **, 0x230) = (void *) (arg0 + (arg2 * 0x10) + 4);
    return func_0025B66C(arg0);
}
