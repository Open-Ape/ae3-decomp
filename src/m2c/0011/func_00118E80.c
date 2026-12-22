#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254E68(void *, M2C_UNK *);           /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
extern M2C_UNK D_006C52D0;

void func_00118E80(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        temp_v0 = func_0041B800(0x40);
        func_00254E68(temp_v0, &D_006C52D0);
        M2C_FIELD(arg0, void **, 0x10) = temp_v0;
        M2C_FIELD(arg0, u8 *, 3) = 1U;
    }
}
