#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E8380();                   /* extern */
s32 func_00252B3C();    /* extern */
M2C_UNK func_00252BA8();              /* extern */
s32 func_00252C18();                             /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026DD4C();                 /* extern */
M2C_UNK func_0026DDC8();                      /* extern */
M2C_UNK func_0026DF68();                      /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_002A7AF8();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006E5100;
extern M2C_UNK D_006E5150;
extern M2C_UNK D_006E5160;
extern M2C_UNK D_006E5170;

void func_00223160(void *arg0) {
    u8 sp[0x10];
    s32 temp_s0;
    void *temp_s0_2;

    temp_s0 = func_00252E1C();
    func_001E8380(&D_006E5150);
    func_001E8380(&D_006E5160);
    func_0026DD4C(sp, func_00252B3C(temp_s0, &D_006E5170, func_00252C18(temp_s0), 0));
    func_0026DF68(sp);
    func_00252BA8(temp_s0, &D_006E5100);
    func_00288530(0x18);
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x38);
    if (temp_s0_2 != NULL) {
        func_002A7AF8(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    M2C_FIELD(arg0, void **, 0x38) = NULL;
    func_0026DDC8(sp);
}
