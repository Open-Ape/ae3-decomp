#include "common.h"
#include "m2c_macros.h"

s32 func_00252B3C();    /* extern */
M2C_UNK func_00252B8C();              /* extern */
s32 func_00252C18();                             /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026DD4C();              /* extern */
M2C_UNK func_0026DDC8();                   /* extern */
M2C_UNK func_0026DF68();                   /* extern */
M2C_UNK func_00284230();                         /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_002B4490();                      /* extern */
extern M2C_UNK D_006E36B0;
extern M2C_UNK D_006E36F0;

s32 func_004E2690(void *arg0) {
    u8 sp[0x10];
    s32 temp_v0;

    func_00284230(arg0 + 0x124);
    if (M2C_FIELD(arg0, u8 *, 0x33) != 0) {
        func_002B4490(arg0 + 0x38);
        func_00288530(0x1E);
        temp_v0 = func_00252E1C();
        func_0026DD4C(sp, func_00252B3C(temp_v0, &D_006E36B0, func_00252C18(temp_v0), 0));
        func_0026DF68(sp);
        func_0026DDC8(sp);
        func_00252B8C(temp_v0, &D_006E36F0);
    }
    return 2;
}
