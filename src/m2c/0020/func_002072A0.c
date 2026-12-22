#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00208A44(void *);                      /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
extern M2C_UNK D_006AD8E8;

void *func_002072A0(void) {
    void *temp_v0;

    temp_v0 = func_0041B800(0xC);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AD8E8;
    func_00208A44(temp_v0 + 8);
    return temp_v0;
}
