#include "common.h"
#include "m2c_macros.h"

s128 func_0010FC30();                 /* extern */
M2C_UNK func_0020B498();              /* extern */
M2C_UNK func_0035AB88();           /* extern */
extern M2C_UNK D_006A3D18;
extern M2C_UNK D_006BA668;
extern M2C_UNK D_006BA670;
extern M2C_UNK D_006BA678;
extern M2C_UNK D_006BA680;
extern M2C_UNK D_006BA688;
extern M2C_UNK D_006BA690;

void func_00452C14(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    func_0035AB88(sp);
    func_0020B498(arg0, sp);
    M2C_FIELD(arg0, s32 *, 0x100) = arg2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A3D18;
    M2C_FIELD(arg0, s128 *, 0xA0) = func_0010FC30(arg1, &D_006BA668);
    M2C_FIELD(arg0, s128 *, 0xB0) = func_0010FC30(arg1, &D_006BA670);
    M2C_FIELD(arg0, s128 *, 0xC0) = func_0010FC30(arg1, &D_006BA678);
    M2C_FIELD(arg0, s128 *, 0xD0) = func_0010FC30(arg1, &D_006BA680);
    M2C_FIELD(arg0, s128 *, 0xE0) = func_0010FC30(arg1, &D_006BA688);
    M2C_FIELD(arg0, s128 *, 0xF0) = func_0010FC30(arg1, &D_006BA690);
}
