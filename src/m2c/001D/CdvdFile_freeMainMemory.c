#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free();

/* Gives back the directory of the archive and the sector buffer once all modules are loaded; the copy of the directory
 * in the memory of the second processor stays. */
s32 CdvdFile_freeMainMemory(void *arg0) {
    void *temp_t7;
    void *temp_t7_2;
    void *var_s0;

    var_s0 = arg0;
    temp_t7 = M2C_FIELD(arg0, void **, 0);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    MemoryManager_free(temp_t7);
block_2:
    temp_t7_2 = M2C_FIELD(var_s0, void **, 4);
    if (temp_t7_2 == NULL) {
        goto block_4;
    }
    MemoryManager_free(temp_t7_2);
block_4:
    M2C_FIELD(var_s0, void **, 4) = NULL;
    M2C_FIELD(var_s0, void **, 0) = NULL;
    return 1;
}
