#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageFiles_free();
M2C_UNK MemoryManager_popGroup();
extern M2C_UNK Scene_vtable;
extern M2C_UNK FortuneScene_vtable;

/* Frees the loaded files and closes the memory group of the fortune telling. */
void FortuneScene_destruct(M2C_UNK **arg0) {
    *arg0 = &FortuneScene_vtable;
    stageFiles_free();
    MemoryManager_popGroup();
    *arg0 = &Scene_vtable;
}
