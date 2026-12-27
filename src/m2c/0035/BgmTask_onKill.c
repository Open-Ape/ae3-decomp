#include "common.h"
#include "m2c_macros.h"

void CTask_kill();
M2C_UNK MemoryManager_free();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK operator_delete();
M2C_UNK BgmTaskState_destruct();

/* Called when the music task is killed: gives back its instruments, its state and the loaded notes, unless these lie
 * in the memory reserved for costume music. */
void BgmTask_onKill(void *arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_s0;
    s32 *temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
    if (temp_a0 != NULL) {
        if (SHandle_isAlive(*temp_a0) & 0xFF) {
            CTask_kill(SHandle_h2p(M2C_FIELD(M2C_FIELD(arg0, M2C_UNK ***, 0x14), M2C_UNK **, 0)));
        }
        temp_a0_2 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK ***, 0x14), s32 **, 0x20);
        if ((temp_a0_2 != NULL) && (M2C_FIELD(arg0, u8 *, 0x18) == 0)) {
            MemoryManager_free(temp_a0_2);
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK ***, 0x14), s32 *, 0x20) = 0;
        }
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
        if (temp_s0 != NULL) {
            BgmTaskState_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        M2C_FIELD(arg0, M2C_UNK ***, 0x14) = NULL;
    }
}
