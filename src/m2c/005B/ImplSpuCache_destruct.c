#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free(s32);
M2C_UNK sceSifFreeSysMemory(s32);

/* Frees the buffer in main memory and the two in the memory of the IOP that the cache for sounds uses. */
void ImplSpuCache_destruct(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_t7 != 0) {
        sceSifFreeSysMemory(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_t7_2 != 0) {
        MemoryManager_free(temp_t7_2);
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_t7_3 != 0) {
        sceSifFreeSysMemory(temp_t7_3);
    }
}
