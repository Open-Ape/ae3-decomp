#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free(s32);
extern s32 D_00697F14;
extern s32 D_00697F18;

/* Gives back the two memory blocks that were reserved for the music of costumes. */
void SoundBgm_freeAllocForCostume(void) {
    if (D_00697F14 != 0) {
        MemoryManager_free(D_00697F14);
        D_00697F14 = 0;
    }
    if (D_00697F18 != 0) {
        MemoryManager_free(D_00697F18);
        D_00697F18 = 0;
    }
}
