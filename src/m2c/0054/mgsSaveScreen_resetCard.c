#include "common.h"
#include "m2c_macros.h"

void CTask_kill();
M2C_UNK MemoryManager_free();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK memset();

/* Fields that sit lower in the Japanese class; named after their offset in the other versions. */
#ifdef VERSION_SCPS_15096
enum { FIELD_620 = 0x61C, FIELD_624 = 0x620, FIELD_628 = 0x624 };
#else
enum { FIELD_620 = 0x620, FIELD_624 = 0x624, FIELD_628 = 0x628 };
#endif

/* Starts the work with the memory card from the beginning and removes the message that is on the screen; used when the
 * screen opens and after an error. */
void mgsSaveScreen_resetCard(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, s32 *, FIELD_624) = -1;
    M2C_FIELD(arg0, s32 *, 0x5E4) = 0;
    memset(arg0 + 0x640, 0, 0x280);
    temp_t7 = M2C_FIELD(arg0, s32 *, FIELD_620);
    if (temp_t7 != 0) {
        MemoryManager_free(temp_t7);
        M2C_FIELD(arg0, s32 *, FIELD_620) = 0;
    }
    if (!(SHandle_isAlive(M2C_FIELD(arg0, s32 *, FIELD_628)) & 0xFF)) {
        return;
    }
    CTask_kill(SHandle_h2p(M2C_FIELD(arg0, s32 *, FIELD_628)));
}
