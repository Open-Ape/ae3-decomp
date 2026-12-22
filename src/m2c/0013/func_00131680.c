#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252C88();                    /* extern */
void *func_00252CD8();                   /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026E704();              /* extern */
M2C_UNK func_0026E7D8();                   /* extern */
M2C_UNK func_0026EA7C();                   /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
extern M2C_UNK (**D_0062E984)();

void func_00131680(void *arg0) {
    u8 sp[0x10];
    s32 temp_a0;
    s32 temp_v0;

    func_0036EDE8(M2C_FIELD(arg0, s32 *, 0xC));
    temp_v0 = func_00252E1C();
    temp_a0 = temp_v0;
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        func_0026E704(sp, func_00252CD8(temp_a0, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8)));
        func_0026EA7C(sp);
        func_0026E7D8(sp);
    }
    func_00252C88(temp_v0, M2C_FIELD(arg0, s32 *, 4));
}
