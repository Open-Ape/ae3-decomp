#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00382B48();
void **func_0041B800(M2C_UNK);
M2C_UNK TrapSingleEntity_construct(void **);
extern void **D_006999BC;

void TrapSingleEntity_create(void) {
    void **temp_v0;

    temp_v0 = func_0041B800(0x8B0);
    TrapSingleEntity_construct(temp_v0);
    D_006999BC = temp_v0;
    func_00382B48();
}
