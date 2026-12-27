#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_destruct_base(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK BgmTaskState_destruct(M2C_UNK **);
extern M2C_UNK BgmTask_vtable;

/* Destroys the music task and frees its memory. */
void BgmTask_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &BgmTask_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
    if (temp_s0 != NULL) {
        BgmTaskState_destruct(temp_s0);
        operator_delete(temp_s0);
        M2C_FIELD(arg0, M2C_UNK ***, 0x14) = NULL;
    }
    CTask_destruct_base(arg0);
    operator_delete(arg0);
}
