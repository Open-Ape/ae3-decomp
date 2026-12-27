#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageFiles_free();
M2C_UNK MemoryManager_popGroup();
extern M2C_UNK Scene_vtable;
extern M2C_UNK MGSEndingScene_vtable;

/* Frees the files of the ending and closes its memory group. */
void MGSEndingScene_destruct(M2C_UNK **arg0) {
    *arg0 = &MGSEndingScene_vtable;
    stageFiles_free();
    MemoryManager_popGroup();
    *arg0 = &Scene_vtable;
}
