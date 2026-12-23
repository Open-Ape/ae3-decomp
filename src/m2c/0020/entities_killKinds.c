#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityTable_killKinds(M2C_UNK **, s32);
extern M2C_UNK **D_00647A5C;

void entities_killKinds(s32 arg0) {
    EntityTable_killKinds(D_00647A5C, arg0);
}
