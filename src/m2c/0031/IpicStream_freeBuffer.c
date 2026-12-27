#include "common.h"
#include "m2c_macros.h"

s32 getTexDb();
M2C_UNK TexDb_removeAt();
M2C_UNK SoundStream_setCallback();
M2C_UNK MemoryManager_free();
M2C_UNK Sg2ExSt_close();

/* Removes the textures of a stream, ends its sound if it has any, and frees the common buffer. */
void IpicStream_freeBuffer(void *arg0) {
    s32 *temp_t7;
    s32 temp_v0;
    s32 var_s1;

    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        temp_v0 = getTexDb();
        var_s1 = 0;
        if ((M2C_FIELD(arg0, s32 *, 0x50) * 2) > 0) {
            do {
                temp_t7 = (var_s1 * 4) + M2C_FIELD(arg0, s32 *, 0x38);
                var_s1 += 1;
                TexDb_removeAt(temp_v0, *temp_t7, 0);
            } while (var_s1 < (M2C_FIELD(arg0, s32 *, 0x50) * 2));
        }
        if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
            Sg2ExSt_close(M2C_FIELD(arg0, s32 *, 0x24));
            SoundStream_setCallback(0);
        }
        MemoryManager_free(M2C_FIELD(arg0, s32 *, 0x1C));
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
