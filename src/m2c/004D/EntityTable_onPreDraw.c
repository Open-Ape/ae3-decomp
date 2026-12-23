#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityTable_preDraw(s32);

void EntityTable_onPreDraw(void *arg0) {
    EntityTable_preDraw(M2C_FIELD(arg0, s32 *, 4));
}
