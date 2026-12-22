#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F24D4(s8 *);                        /* extern */
M2C_UNK func_0035862C(s8 *);                        /* extern */
s8 *func_0041B800(M2C_UNK);                         /* extern */
extern s8 *D_00697D28;

void func_00359128(void) {
    s8 *temp_v0;

    temp_v0 = func_0041B800(0x18);
    func_001F24D4(temp_v0);
    D_00697D28 = temp_v0;
    func_0035862C(temp_v0);
}
