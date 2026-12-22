#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_00331758(s32);                         /* extern */
s32 func_00350988();                                /* extern */

void func_00331714(void *arg0) {
    if (func_00350988() != 0) {
        return;
    }
    func_00331758(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x40), s32 *, 4));
}
