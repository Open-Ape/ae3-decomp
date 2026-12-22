#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_004CCEE0(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_0063F968;

void func_001EA70C(void) {
    M2C_UNK *temp_v0;

#ifdef VERSION_SCPS_15096
    temp_v0 = func_0041B800(0x2C);
#else
    temp_v0 = func_0041B800(0x3C);
#endif
    func_004CCEE0(temp_v0);
    D_0063F968 = temp_v0;
}
