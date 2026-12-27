#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK MusicState_construct(M2C_UNK **);
extern M2C_UNK **D_006477E8;

/* Makes the manager of the music in the stages when the game loads its lasting data. */
void music_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x60);
    MusicState_construct(temp_v0);
    D_006477E8 = temp_v0;
}
