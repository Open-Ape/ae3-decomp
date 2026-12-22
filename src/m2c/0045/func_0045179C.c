#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010EFE0(s32, s32);                    /* extern */
void *func_0020B130(s32);                           /* extern */
extern M2C_UNK (*D_006A3568)();

void func_0045179C(void *arg0) {
    if (func_00450C48(arg0) != 0) {
        func_0010EFE0(M2C_FIELD(func_0020B130(arg0 + 0x10), s32 *, 0xE0), M2C_FIELD(arg0, s32 *, 4));
    }
}
