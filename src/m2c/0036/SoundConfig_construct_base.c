#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK SoundConfigImpl_construct(M2C_UNK **);

/* Makes the object for the sound options with its data block of 0x70 bytes; this copy is not used. */
void SoundConfig_construct_base(M2C_UNK ***arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x70);
    SoundConfigImpl_construct(temp_v0);
    *arg0 = temp_v0;
}
