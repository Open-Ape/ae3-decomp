#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
M2C_UNK deque_construct_base_SoundBdRequest();

/* Makes the loader for files with samples, with an empty queue, when the sound system starts. */
void SoundBdLoader_construct(void *arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_v0;

    temp_v0 = operator_new(0x34);
    deque_construct_base_SoundBdRequest(temp_v0, sp, 0);
    M2C_FIELD(temp_v0, s32 *, 0x28) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
