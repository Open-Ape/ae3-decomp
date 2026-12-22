#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252B70(void **, M2C_UNK *, s32, M2C_UNK); /* extern */
s32 func_00252C18(void **);                         /* extern */
M2C_UNK func_00252C38(void **);                     /* extern */
extern M2C_UNK D_00649448;

void func_00255B6C(void) {
    void **temp_v0;

    temp_v0 = func_00252E1C();
    func_00252C38(temp_v0);
    func_00252B70(temp_v0, &D_00649448, func_00252C18(temp_v0), 0);
}
