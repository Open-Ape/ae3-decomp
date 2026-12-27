#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK PathSequenceData_destruct(M2C_UNK **);

/* Deletes one motion sequence of the map while all of them are unloaded. */
void PathSequenceDestroyer_call(s32 arg0, s32 arg1, M2C_UNK **arg2) {
    if (arg2 != NULL) {
        PathSequenceData_destruct(arg2);
        operator_delete(arg2);
    }
}
