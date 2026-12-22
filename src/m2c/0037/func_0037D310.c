#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00382B48();                            /* extern */
void **func_0041B800(M2C_UNK);                      /* extern */
M2C_UNK func_005E7F5C(void **);                     /* extern */
extern void **D_006999BC;

void func_0037D310(void) {
    void **temp_v0;

    temp_v0 = func_0041B800(0x8B0);
    func_005E7F5C(temp_v0);
    D_006999BC = temp_v0;
    func_00382B48();
}
