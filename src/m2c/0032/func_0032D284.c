#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344644();        /* extern */
void func_0032D2B8();                     /* static */

void func_0032D284(void *arg0) {
    void *b = M2C_FIELD(arg0, void **, 4);
    func_00344644(M2C_FIELD(arg0, s32 *, 0x6C), b, 8);
    func_0032D2B8(arg0);
}
