#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityTable_clear(M2C_UNK **);
extern M2C_UNK **D_00647A5C;
extern s32 D_00647A60;

void entities_clear(void) {
    D_00647A60 += 1;
    EntityTable_clear(D_00647A5C);
}
