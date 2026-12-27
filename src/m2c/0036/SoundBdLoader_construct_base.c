#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
M2C_UNK deque_initializeMap_SoundBdRequest();
M2C_UNK deque_constructIterator_SoundBdRequest();

/* Makes the loader for files with samples with an empty queue; copy for derived classes, not used. */
void SoundBdLoader_construct_base(void *arg0) {
    u8 scratch[16];
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    void *var_s1;

    var_s1 = arg0;
    temp_v0 = operator_new(0x34);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    deque_constructIterator_SoundBdRequest((u8 *)temp_v0 + 8);
    deque_constructIterator_SoundBdRequest((u8 *)var_s0 + 0x18);
    deque_initializeMap_SoundBdRequest(var_s0, 0);
    M2C_FIELD(var_s0, s32 *, 0x28) = 0;
    M2C_FIELD(var_s0, s32 *, 0x2C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x30) = 0;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = var_s0;
    M2C_FIELD(var_s1, s32 *, 0x14) = 0;
    M2C_FIELD(var_s1, s32 *, 0x10) = 0;
    M2C_FIELD(var_s1, s32 *, 0xC) = 0;
    M2C_FIELD(var_s1, s32 *, 8) = 0;
    M2C_FIELD(var_s1, s32 *, 4) = 0;
    return;
}
