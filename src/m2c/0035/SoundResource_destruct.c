#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK sound_ImplResource_destruct(M2C_UNK **);

/* Frees the set of sounds that the holder points to, when the set is removed from the list. */
void SoundResource_destruct(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        sound_ImplResource_destruct(temp_s0);
        operator_delete(temp_s0);
    }
}
