#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageFiles_free();
M2C_UNK MemoryManager_popGroup();
M2C_UNK operator_delete(M2C_UNK **);
extern s32 D_006931D0;
extern M2C_UNK Scene_vtable;
extern M2C_UNK MGSGameoverScene_vtable;

/* Frees the files of the game over scene, closes its memory group and releases the object. */
void MGSGameoverScene_delete(M2C_UNK **arg0) {
    *arg0 = &MGSGameoverScene_vtable;
    stageFiles_free();
    MemoryManager_popGroup();
    D_006931D0 = 0;
    *arg0 = &Scene_vtable;
    operator_delete(arg0);
}
