#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020BD78(void *, M2C_UNK, f32);        /* extern */
void **func_00221644();                             /* extern */
f32 func_00381D58(f32);                             /* extern */

void func_005F9538(void *arg0) {
    func_0020BD78(M2C_FIELD(arg0, void **, 0x14) + 0x80, 0, func_00381D58(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0xF34)));
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(func_00221644(), s128 *, 0x30);
}
