#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK **D_006477E8;

/* Frees the manager of the music in the stages when the game unloads its lasting data. */
void music_delete(void) {
    operator_delete(D_006477E8);
    D_006477E8 = NULL;
}
