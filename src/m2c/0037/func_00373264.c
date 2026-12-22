#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                 /* extern */
M2C_UNK func_005D14EC();                         /* extern */
extern M2C_UNK D_006B4B50;
extern M2C_UNK D_006B4BC8;

void *func_00373264(void *arg0, void *arg1, f32 fparg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0xA0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B4BC8;
    func_005D14EC(temp_v0 + 0x10);
    M2C_FIELD(temp_v0, f32 *, 0x90) = fparg0;
    M2C_FIELD(temp_v0, s128 *, 0x50) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B4B50;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    return temp_v0;
}
