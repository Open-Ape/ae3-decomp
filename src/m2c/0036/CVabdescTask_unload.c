#include "common.h"
#include "m2c_macros.h"
#include "game/sound/CVabdescTask.h"

M2C_UNK FileBuffer_destruct(s32);
void CTask_kill(s32);
M2C_UNK MemoryManager_free(s32);
s32 SHandle_h2p(s32);
M2C_UNK vab_close(s32);
M2C_UNK operator_delete(s32);

/* Gives back everything the set holds: its number in the sound library, the header in main memory (unless somebody
 * else owns it) and its block of sound memory. */
void CVabdescTask_unload(CVabdescTask *self) {
    s32 temp_s0;

    if (M2C_FIELD(self, s32 *, 0x14) != 0) {
        vab_close(self->unknown_18);
        temp_s0 = M2C_FIELD(self, s32 *, 0x14);
        if (temp_s0 != 0) {
            FileBuffer_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        M2C_FIELD(self, s32 *, 0x14) = 0;
    }
    if (self->unknown_28 != 0) {
        vab_close(self->unknown_18);
        if (self->unknown_2C == 0) {
            MemoryManager_free(self->unknown_28);
            self->unknown_28 = 0;
        }
    }
    CTask_kill(SHandle_h2p(self->unknown_24));
}
