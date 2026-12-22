#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_00223160(void *);                      /* extern */
M2C_UNK func_002A8D84(void *);                      /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_00224928(void *arg0) {
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x1DC)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x1DC)));
    }
    func_002A8D84(arg0 + 0xC);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    func_00223160(arg0);
}
