#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK ActionSequences_read(M2C_UNK **, s32);

/* Reads the path sequences of a stage from the contents of its actionseq file, when the player enters the area. */
void ActionSequences_construct(M2C_UNK ***arg0, s32 arg1) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x20);
    ActionSequences_read(temp_v0, arg1);
    *arg0 = temp_v0;
}
