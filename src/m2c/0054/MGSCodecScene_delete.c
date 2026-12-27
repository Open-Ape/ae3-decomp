#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageFiles_free();
M2C_UNK MemoryManager_popGroup();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Scene_vtable;
extern M2C_UNK MGSCodecScene_vtable;

/* Frees the files of the radio scene, closes its memory group and releases the object. */
void MGSCodecScene_delete(M2C_UNK **arg0) {
    *arg0 = &MGSCodecScene_vtable;
    stageFiles_free();
    MemoryManager_popGroup();
    *arg0 = &Scene_vtable;
    operator_delete(arg0);
}
