#include "common.h"
#include "m2c_macros.h"

void *func_00221CC4(void);                            /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern u8 D_00647930;
extern M2C_UNK D_006B0110;

void *func_0029BFF0(void) {
    M2C_UNK **temp_v0;

#ifndef VERSION_SCPS_15096
    if (D_00647930 != 0) {
        return func_00221CC4();
    }
#endif
    temp_v0 = func_0041B800(0x40);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B0110;
    return temp_v0;
}
