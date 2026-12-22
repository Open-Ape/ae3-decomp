#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033BCDC(s32);                         /* extern */
M2C_UNK func_0033C4F0(void *);                      /* extern */

void func_0033CA58(void *arg0) {
    s32 temp_t7;

    func_0033C4F0(M2C_FIELD(arg0, void **, 4));
    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0xC);
    if (temp_t7 != 0) {
        func_0033BCDC(temp_t7);
    }
}
