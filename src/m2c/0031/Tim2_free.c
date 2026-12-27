#include "common.h"
#include "m2c_macros.h"

s32 getTexDb();
M2C_UNK TexDb_removeAt(s32, s32, M2C_UNK);
s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK MemoryManager_free(s32);

/* Removes the picture from the texture database and frees it, if there is one. */
void Tim2_free(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        TexDb_removeAt(getTexDb(), M2C_FIELD(arg0, s32 *, 4), 0);
        M2C_FIELD(arg0, s32 *, 4) = -1;
        MemoryManager_free(M2C_FIELD(arg0, s32 *, 0));
        M2C_FIELD(arg0, s32 *, 0) = 0;
    }
}
