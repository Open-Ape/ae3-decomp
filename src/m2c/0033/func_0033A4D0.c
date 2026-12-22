#include "common.h"
#include "m2c_macros.h"

s32 func_0023C168(void *, const void *);                 /* extern */
void func_0035AB88(void *, const char *);                      /* extern */

s32 func_0033A4D0(void **arg0, const char *key) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(*arg0, s32 *, 0xFC);
    func_0035AB88(sp, key);
    return func_0023C168((void *)temp_s0, sp);
}
