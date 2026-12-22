#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
M2C_UNK func_004D998C();             /* extern */
extern M2C_UNK D_006B03B8;

void *func_002BD9EC(void) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x50);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B03B8;
    func_004D998C(temp_v0 + 0x14, 0);
    return temp_v0;
}
