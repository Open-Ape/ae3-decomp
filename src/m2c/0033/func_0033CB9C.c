#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0032143C(void *, M2C_UNK);             /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
extern M2C_UNK D_006B33B8;

void *func_0033CB9C(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x10);
    func_0032143C(temp_v0, 0x65);
    M2C_FIELD(temp_v0, s32 *, 0xC) = arg0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B33B8;
    return temp_v0;
}
