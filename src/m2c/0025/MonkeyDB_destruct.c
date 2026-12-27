#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free(s32);

void MonkeyDB_destruct(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        MemoryManager_free(temp_t7);
    }
}
