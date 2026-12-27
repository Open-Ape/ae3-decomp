#include "common.h"
#include "m2c_macros.h"

M2C_UNK SpuLocalMemory_reserveDspAreas();

/* Prepares the management of the sound chip's memory; copy for derived classes, not used. */
void SpuLocalMemory_construct_base(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x5010;
    M2C_FIELD(arg0, s32 *, 4) = 0x1E0000;
    SpuLocalMemory_reserveDspAreas(arg0);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}
