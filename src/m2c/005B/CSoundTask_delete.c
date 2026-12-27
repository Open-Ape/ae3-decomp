#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK CSoundTask_vtable;

/* Destroys the top task of the sound system and frees its memory, after it was killed. */
void CSoundTask_delete(M2C_UNK **arg0) {
    *arg0 = &CSoundTask_vtable;
    CTask_destruct_base(arg0);
    operator_delete(arg0);
}
