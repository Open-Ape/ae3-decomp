#include "common.h"
#include "m2c_macros.h"
void func_0020B2FC();
void func_0020B3B8();
void *func_0020B3F4();
s32 func_00221644();

void func_004B3748(void *arg0) {
    u8 sp[0x10];
    void **temp_t6;

    if (M2C_FIELD(arg0, u8 *, 0x30D0) != 0) {
        func_0020B2FC(sp, func_00221644());
        func_0020B3F4(arg0 + 0x550, (*(s32 *)(sp + 0)));
        func_0020B3B8(sp);
        M2C_FIELD(arg0, u8 *, 0x30D0) = 0U;
    }
    temp_t6 = M2C_FIELD(arg0, void ***, 0x90);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB4), s128 *, 0x40);
    M2C_FIELD(*temp_t6, M2C_UNK (**)(void **, void *), 0x68)(temp_t6, arg0 + 0x90);
}
