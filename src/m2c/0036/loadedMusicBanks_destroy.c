#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK vector_destruct_base_String(M2C_UNK **);
M2C_UNK vector_destroyPointers_String(M2C_UNK *, s32, M2C_UNK);
extern M2C_UNK **D_00698020;

/* Deletes the list of loaded music data when the sound system ends. */
void loadedMusicBanks_destroy(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00698020;
    if (temp_s0 == NULL) {
        return;
    }
    vector_destroyPointers_String(M2C_FIELD(temp_s0, M2C_UNK **, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
    vector_destruct_base_String(temp_s0);
    operator_delete(temp_s0);
}
