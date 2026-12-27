#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
M2C_UNK vector_destruct_EnvSe(void *);
M2C_UNK vector_destroyRange_EnvSe(s32, s32, M2C_UNK);

/* Second copy of the destructor of the list of sounds of the surroundings. */
void EnvSeHolder_destruct_base(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        return;
    }
    vector_destroyRange_EnvSe(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
    vector_destruct_EnvSe(temp_s0);
    operator_delete(temp_s0);
}
