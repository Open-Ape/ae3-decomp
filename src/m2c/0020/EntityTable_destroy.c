#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK EntityTable_destruct_base(M2C_UNK **);
M2C_UNK EntityTable_clear(M2C_UNK **);
extern M2C_UNK **D_00647A58;
extern M2C_UNK **D_00647A5C;
extern s32 D_00647A60;
extern M2C_UNK EntityTable_vtable;

void EntityTable_destroy(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00647A5C;
    D_00647A60 += 1;
    if (temp_s0 != NULL) {
        EntityTable_clear(temp_s0);
        D_00647A58 = NULL;
        *temp_s0 = &EntityTable_vtable;
        EntityTable_destruct_base(temp_s0);
        operator_delete(temp_s0);
    }
    D_00647A5C = NULL;
}
