#include "common.h"
#include "m2c_macros.h"

void **func_0025B66C(void *);                       /* extern */
M2C_UNK func_0050CB78(u8 *, const u8 *);                      /* extern */

void **func_0025B758(void *arg0, const u8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x214) = 0;
    func_0050CB78(arg0 + 0x220, arg1);
    M2C_FIELD(arg0, void **, 0x230) = (void *) (arg0 + 4);
    return func_0025B66C(arg0);
}
