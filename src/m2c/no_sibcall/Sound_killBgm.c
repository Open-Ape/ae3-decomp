#include "common.h"
#include "m2c_macros.h"

s128 *CTask_findPath();
void CTask_killChild();
s32 SHandle_h2p();
s32 SHandle_isAlive();
extern void *D_00697F10;
extern M2C_UNK D_00714140;

/* Removes a piece of background music from the folder of the running music. */
void Sound_killBgm(s32 arg0, s128 *arg1) {
    if (SHandle_isAlive(arg1) & 0xFF) {
        CTask_killChild(SHandle_h2p(CTask_findPath(SHandle_h2p(M2C_FIELD(D_00697F10, s128 **, 0xC)), &D_00714140)), arg1);
    }
}
