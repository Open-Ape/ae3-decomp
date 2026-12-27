/* matching device: -fforce-addr for retail instruction order */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void * monkeyProcess_createFall();
void monkeyTask_start();
extern M2C_UNK monkey_BlowupProcess_vtable;

void *monkeyProcess_createBlowup(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a1;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    void *temp_v0;
    void *var_s0;

    var_s4 = arg0;
    var_s1 = arg3 & 0xFF;
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = _Znwj(0x1C);
    M2C_FIELD(temp_v0, s32 *, 8) = var_s2;
    M2C_FIELD(temp_v0, s32 *, 0xC) = var_s3;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &monkey_BlowupProcess_vtable;
    temp_a1 = var_s1;
    M2C_FIELD(temp_v0, s32 *, 4) = var_s4;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    var_s1 = (s32) (temp_v0 + 0x10);
    M2C_FIELD(temp_v0, s8 *, 0x18) = 0;
    monkeyTask_start(var_s1, monkeyProcess_createFall(var_s4, temp_a1));
    return var_s0;
}
