#include "common.h"
#include "m2c_macros.h"

s32 func_00252B3C();    /* extern */
M2C_UNK func_00252B8C();              /* extern */
s32 func_00252C18();                             /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026DD4C();                 /* extern */
M2C_UNK func_0026DDC8();                      /* extern */
M2C_UNK func_0026DF68();                      /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_002A8D84();                         /* extern */
extern M2C_UNK D_0071D2A0;
extern M2C_UNK D_0071D350;

void func_00387F10(s32 arg0) {
    u8 sp[0x10];
    s32 temp_v0;

    temp_v0 = func_00252E1C();
    func_0026DD4C(sp, func_00252B3C(temp_v0, &D_0071D2A0, func_00252C18(temp_v0), 0));
    func_0026DF68(sp);
    func_002A8D84(arg0 + 0x10);
    func_00288530(0x19);
    func_00252B8C(temp_v0, &D_0071D350);
    func_0026DDC8(sp);
}
