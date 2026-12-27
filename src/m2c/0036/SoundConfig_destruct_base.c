#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK SoundConfigImpl_destruct(M2C_UNK **);

/* Frees the data block of the object for the sound options; this copy is not used. */
void SoundConfig_destruct_base(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        SoundConfigImpl_destruct(temp_s0);
        operator_delete(temp_s0);
    }
}
