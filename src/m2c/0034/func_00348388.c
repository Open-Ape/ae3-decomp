#include "common.h"
#include "m2c_macros.h"

void func_003482C0(void *, void *, s32, const char *, f32);
extern const char D_00711D98[];

void func_00348388(void *arg0) {
    func_003482C0(arg0, arg0 + 4, 2, D_00711D98, 1.0f);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}
