#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00441F40();                      /* extern */
void func_004F2224();                     /* static */
extern M2C_UNK D_006AE798;

void func_004F203C(void *arg0) {
    u8 pad[0x30];
    s128 z;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    func_004F2224((u8 *)arg0 + 0x10);
    M2C_FIELD(arg0, M2C_UNK **, 0x410) = &D_006AE798;
    func_00441F40((u8 *)arg0 + 0x420);
    z = 0;
    M2C_FIELD(arg0, s128 *, 0x470) = z;
    M2C_FIELD(arg0, s128 *, 0x480) = z;
}
