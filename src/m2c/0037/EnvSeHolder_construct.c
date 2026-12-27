#include "common.h"
#include "m2c_macros.h"

void **operator_new();
M2C_UNK vector_construct_EnvSe();

/* Makes the empty list of sounds of the surroundings. */
void EnvSeHolder_construct(void ***arg0) {
    u8 sp[0x10];
    void **temp_v0;

    temp_v0 = operator_new(0xC);
    vector_construct_EnvSe(temp_v0, sp);
    *arg0 = temp_v0;
}
