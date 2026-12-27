#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_M_mutate(void **, M2C_UNK, s32, M2C_UNK);
extern void *D_00744CD0;

/* Forgets the name of the area music that was loaded last. */
void bgm_clearAreaMusicName(void) {
    string_M_mutate(&D_00744CD0, 0, M2C_FIELD(D_00744CD0, s32 *, -0xC), 0);
}
