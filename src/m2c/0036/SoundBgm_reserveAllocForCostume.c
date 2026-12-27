#include "common.h"
#include "m2c_macros.h"

s32 MemoryManager_allocate(M2C_UNK, M2C_UNK *, M2C_UNK *);
extern s32 D_00697F14;
extern s32 D_00697F18;
extern M2C_UNK D_00714388;
extern M2C_UNK D_007143B8;
extern M2C_UNK D_007143E0;

/* Size of the second buffer. */
#ifdef VERSION_SCPS_15096
#define COSTUME_SIZE 0x10000
#else
#define COSTUME_SIZE 0x299B
#endif

/* Allocates the two buffers for the music of a costume, one for the description of the sounds and one for the notes,
 * once at the start. */
void SoundBgm_reserveAllocForCostume(void) {
    if (D_00697F14 == 0) {
        D_00697F14 = MemoryManager_allocate(0x1000, &D_007143B8, &D_00714388);
    }
    if (D_00697F18 == 0) {
        D_00697F18 = MemoryManager_allocate(COSTUME_SIZE, &D_007143E0, &D_00714388);
    }
}
