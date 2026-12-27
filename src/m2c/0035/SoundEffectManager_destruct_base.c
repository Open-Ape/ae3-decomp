#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK vector_free_SoundHandle();
M2C_UNK vector_destroyRange_SoundHandle();
void vector_free_SoundResource();

/* Frees the lists of the manager; the copy of the destructor for derived classes, never called. */
void SoundEffectManager_destruct_base(M2C_UNK **arg0) {
    M2C_UNK *var_s0;

    var_s0 = *arg0;
    if (var_s0 == NULL) {
        goto block_3;
    }
    vector_free_SoundResource((u8 *)var_s0 + 0xC);
    vector_destroyRange_SoundHandle(M2C_FIELD(var_s0, M2C_UNK **, 0), M2C_FIELD(var_s0, s32 *, 4), 0);
    vector_free_SoundHandle(var_s0);
    operator_delete(var_s0);
    return;
block_3:
    return;
}
