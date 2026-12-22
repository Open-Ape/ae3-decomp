#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00181A00();             /* extern */
M2C_UNK func_00606638();                      /* extern */

void func_00606B68(s32 arg0, void *arg1) {
    if (M2C_FIELD(arg1, f32 *, 0xD0) > 0.0f) {
        func_00181A00(arg1 + 0x5C, 1);
    }
    func_00606638(arg1 + 0xE8);
}
