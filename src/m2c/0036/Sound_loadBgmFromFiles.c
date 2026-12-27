#include "common.h"
#include "m2c_macros.h"

M2C_UNK *CTask_AddTask();
M2C_UNK *CTask_getFolder();
M2C_UNK *SHandle_h2p();
M2C_UNK *operator_new();
extern M2C_UNK *D_00697F10;
extern M2C_UNK D_00714140;

void BgmTask_construct(void *, s32);
void BgmTask_loadMidi(void *, void *, void *, void *);
/* Makes a piece of background music from three given files (notes, instrument header, samples) and returns its handle,
 * without the music table. */
M2C_UNK *Sound_loadBgmFromFiles(s32 arg0, M2C_UNK *arg1, u8 *arg2, u8 *arg3) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;
    u8 *var_s2;
    u8 *var_s3;

    var_s1 = arg1;
    var_s2 = arg2;
    var_s3 = arg3;
    temp_v0 = operator_new(0x40);
    var_s0 = temp_v0;
    BgmTask_construct(temp_v0, 0);
    temp_v0_2 = CTask_AddTask(SHandle_h2p(CTask_getFolder(SHandle_h2p(M2C_FIELD(D_00697F10, M2C_UNK **, 0xC)), &D_00714140)), var_s0);
    var_s0 = temp_v0_2;
    BgmTask_loadMidi(SHandle_h2p(temp_v0_2), var_s1, var_s2, var_s3);
    return var_s0;
}
