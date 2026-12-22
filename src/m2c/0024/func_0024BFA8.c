#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E788(M2C_UNK);                     /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_003F7D58(s32);                         /* extern */

void func_0024BFA8(void *arg0) {
#ifdef VERSION_SCPS_15096
    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x6C) != 0) {
            func_003F7D58(M2C_FIELD(arg0, s32 *, 0x24));
            func_0035E788(0);
        }
        func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x1C));
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
#else
    if (M2C_FIELD(arg0, s32 *, 0x28) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x7C) != 0) {
            func_003F7D58(M2C_FIELD(arg0, s32 *, 0x30));
            func_0035E788(0);
        }
        func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x28));
        M2C_FIELD(arg0, s32 *, 0x28) = 0;
    }
#endif
}
