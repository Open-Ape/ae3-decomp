#include "common.h"
#include "m2c_macros.h"

M2C_UNK *CTask_AddTask();
void CTask_setSubname(M2C_UNK *, M2C_UNK *);
M2C_UNK *CTask_getFolder();
void SpuMemTask_construct(void *, M2C_UNK *);
M2C_UNK SpuMemTask_allocate();
M2C_UNK *SHandle_h2p();
M2C_UNK *operator_new();
extern M2C_UNK *D_00697F10;
extern M2C_UNK D_007140B8;

/* Reserves sound memory for a set of instruments and returns the handle of the task that holds it; called while
 * instruments are loaded. */
M2C_UNK *Sound_createSpuMem(s32 arg0, s32 arg1, M2C_UNK *arg2, M2C_UNK *arg3) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;
    M2C_UNK *var_s3;
    s32 var_s2;

    var_s0 = arg3;
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = operator_new(0x18);
    var_s1 = temp_v0;
    SpuMemTask_construct(temp_v0, var_s0);
    temp_v0_2 = CTask_AddTask(SHandle_h2p(CTask_getFolder(SHandle_h2p(M2C_FIELD(D_00697F10, M2C_UNK **, 0xC)), &D_007140B8)), var_s1);
    var_s0 = temp_v0_2;
    SpuMemTask_allocate(SHandle_h2p(temp_v0_2), var_s2);
    CTask_setSubname(SHandle_h2p(var_s0), var_s3);
    return var_s0;
}
