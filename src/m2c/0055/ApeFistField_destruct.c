#include "common.h"
#include "m2c_macros.h"

M2C_UNK ProcessList_destruct();
M2C_UNK stageFiles_free();
M2C_UNK MemoryManager_popGroup();
extern M2C_UNK Scene_vtable;
extern M2C_UNK ApeFistField_vtable;

/* Gives back the files and the memory group of the Ape Fist scene and ends its three frame parts. */
void ApeFistField_destruct(M2C_UNK **arg0) {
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
    return;
}
