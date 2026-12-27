#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free(s32);
extern s32 D_0063F038;

/* Frees the shared block containing all 42 enemy animation tables when static game data is unloaded. */
void enemy_System_unloadAnimSequence(void) {
    MemoryManager_free(D_0063F038);
}
