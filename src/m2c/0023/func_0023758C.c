#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025D074();                      /* extern */
s32 func_0025D424();                 /* extern */

s32 func_0023758C(void) {
    u8 sp[0x20];
    func_0025D074(sp);
    return func_0025D424(sp, 5) == 0;
}
