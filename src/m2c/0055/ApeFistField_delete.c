#include "common.h"
#include "m2c_macros.h"

M2C_UNK ProcessList_destruct();
M2C_UNK stageFiles_free();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK MemoryManager_popGroup();
M2C_UNK operator_delete();
M2C_UNK ApeFistFrameBegin_destruct();
M2C_UNK ApeFistFrameScreen_destruct();
M2C_UNK ApeFistFrameEnd_destruct();
extern M2C_UNK Scene_vtable;
extern M2C_UNK ApeFistField_vtable;

/* Ends the Ape Fist scene like the destructor and frees its memory. */
void ApeFistField_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &ApeFistField_vtable;
    var_s0 = arg0;
    stageFiles_free();
    MemoryManager_popGroup();
    ApeFistFrameEnd_destruct((u8 *)var_s0 + 0x14);
    ApeFistFrameScreen_destruct((u8 *)var_s0 + 0x10);
    ApeFistFrameBegin_destruct((u8 *)var_s0 + 0xC);
    ProcessList_destruct((u8 *)var_s0 + 8);
    *var_s0 = &Scene_vtable;
    operator_delete(var_s0);
    return;
}
