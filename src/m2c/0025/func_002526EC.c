#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_0050AF24(void *);                      /* extern */
extern M2C_UNK D_006AF350;

void func_002526EC(void *arg0) {
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = func_0041B800(0x50);
    func_0050AF24(temp_v0);
    M2C_FIELD(arg0, void **, 0) = temp_v0;
    temp_v0_2 = func_0041B800(8);
    M2C_FIELD(arg0, void **, 4) = temp_v0_2;
    M2C_FIELD(temp_v0_2, s32 *, 4) = 0;
    M2C_FIELD(temp_v0_2, M2C_UNK **, 0) = &D_006AF350;
}
