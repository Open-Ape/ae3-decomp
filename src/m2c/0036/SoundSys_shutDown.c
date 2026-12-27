#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_free();
M2C_UNK Sound_createState();
M2C_UNK Sound_shutDown();
M2C_UNK MemoryManager_free();
M2C_UNK *operator_new();
extern void *D_00697F10;
extern s32 *D_00697F24;
extern s32 *D_00697F28;
extern M2C_UNK *D_006B3EB0;

/* Ends the sound system when the static data of the game is unloaded or the program stops. */
void SoundSys_shutDown(void) {
    M2C_UNK *temp_v0;

#ifdef VERSION_SCPS_15096
    D_00697F24 = NULL;
    D_00697F28 = NULL;
#else
    MemoryManager_free(D_00697F24);
    D_00697F24 = NULL;
    MemoryManager_free(D_00697F28);
    D_00697F28 = NULL;
#endif
    if (D_006B3EB0 == NULL) {
        temp_v0 = operator_new(0x34);
        Sound_construct(temp_v0);
        D_006B3EB0 = temp_v0;
    }
    if (D_00697F10 == NULL) {
        Sound_createState(D_006B3EB0);
    }
    Sound_shutDown(D_006B3EB0);
    SoundStream_free();
}
