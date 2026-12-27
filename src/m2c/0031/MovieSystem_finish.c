#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK MemoryManager_free(s32);
M2C_UNK RemoveIntcHandler(M2C_UNK, s32);
extern s32 D_00696FC0;
extern s32 D_00696FC4;

/* Stops counting the fields of the picture and frees the queue memory of the picture decoder when the game ends. */
void MovieSystem_finish(void) {
    RemoveIntcHandler(3, D_00696FC4);
    MemoryManager_free(D_00696FC0);
}
