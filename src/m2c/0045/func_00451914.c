#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010F00C(s32, s32);
void *entities_find_0020B130(s32);
s32 func_00450C48();

void func_00451914(void *arg0) {
    if (func_00450C48(arg0) != 0) {
        func_0010F00C(M2C_FIELD(entities_find_0020B130(arg0 + 0x10), s32 *, 0xE0), M2C_FIELD(arg0, s32 *, 0x38));
    }
}
