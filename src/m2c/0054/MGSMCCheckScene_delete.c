#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageFiles_free();
M2C_UNK MemoryManager_popGroup();
M2C_UNK operator_delete(M2C_UNK **);
extern s32 D_006939C8;
extern M2C_UNK Scene_vtable;
extern M2C_UNK MGSMCCheckScene_vtable;

/* Frees the files of the memory card check, closes its memory group and releases the object. */
void MGSMCCheckScene_delete(M2C_UNK **arg0) {
    *arg0 = &MGSMCCheckScene_vtable;
    stageFiles_free();
    MemoryManager_popGroup();
    D_006939C8 = 0;
    *arg0 = &Scene_vtable;
    operator_delete(arg0);
}
