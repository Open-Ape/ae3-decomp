#include "common.h"
#include "m2c_macros.h"

s32 func_00284178();
void EntityTable_draw(s32 arg0);

void EntityTable_onDraw(void *arg0) {
    if (func_00284178() != 0) {
        return;
    }
    EntityTable_draw(M2C_FIELD(arg0, s32 *, 4));
}
