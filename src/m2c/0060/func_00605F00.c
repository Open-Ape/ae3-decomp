#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003785C8();                         /* extern */

void func_00605F00(void *arg0) {
    M2C_FIELD(arg0, s128 *, 0xA0) = (s128) M2C_FIELD(arg0, s128 *, 0x110);
    M2C_FIELD(arg0, s128 *, 0xB0) = (s128) M2C_FIELD(arg0, s128 *, 0x120);
    M2C_FIELD(arg0, s128 *, 0xC0) = (s128) M2C_FIELD(arg0, s128 *, 0x130);
    M2C_FIELD(arg0, s128 *, 0xD0) = (s128) M2C_FIELD(arg0, s128 *, 0x140);
    M2C_FIELD(arg0, s128 *, 0xE0) = (s128) M2C_FIELD(arg0, s128 *, 0x150);
    M2C_FIELD(arg0, s128 *, 0xF0) = (s128) M2C_FIELD(arg0, s128 *, 0x160);
    M2C_FIELD(arg0, s128 *, 0x100) = (s128) M2C_FIELD(arg0, s128 *, 0x170);
    func_003785C8(M2C_FIELD(arg0, s32 *, 0x180));
}
