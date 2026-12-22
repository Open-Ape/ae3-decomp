#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084();                 /* extern */
s32 func_003705AC();                                /* extern */
void *func_0041B800();                       /* extern */
M2C_UNK func_004CF584();              /* extern */
extern s32 D_006AD7B8;

void func_001EEA8C(void *arg0) {
    u8 sp[0x10];
    void *temp_v0;

    func_001EF084(arg0, func_003705AC());
    M2C_FIELD(arg0, s32 **, 0) = &D_006AD7B8;
    temp_v0 = func_0041B800(8);
    func_004CF584(temp_v0, sp);
    M2C_FIELD(arg0, void **, 0x14) = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
}
