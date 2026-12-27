#include "common.h"
#include "m2c_macros.h"

M2C_UNK trapMonitor_connectConsoles();
void **operator_new(M2C_UNK);
M2C_UNK TrapSingleEntity_construct(void **);
extern void **D_006999BC;

void TrapSingleEntity_create(void) {
    void **temp_v0;

    temp_v0 = operator_new(0x8B0);
    TrapSingleEntity_construct(temp_v0);
    D_006999BC = temp_v0;
    trapMonitor_connectConsoles();
}
