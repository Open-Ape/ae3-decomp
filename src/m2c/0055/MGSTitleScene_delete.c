#include "common.h"
#include "m2c_macros.h"

M2C_UNK textFiles_remove();
M2C_UNK StaticDataBuffer_removeArchives();
M2C_UNK stageFiles_free();
M2C_UNK Octaword_fromText();
M2C_UNK MemoryManager_popGroup();
M2C_UNK operator_delete();
extern s32 playerDataBuffer;
extern s32 D_00693ED0;
extern M2C_UNK Scene_vtable;
extern M2C_UNK MGSTitleScene_vtable;
extern M2C_UNK D_00701270;

/* Destroys the title screen and frees its memory. */
void MGSTitleScene_delete(M2C_UNK **arg0) {
    u8 sp[0x20];
    *arg0 = &MGSTitleScene_vtable;
    Octaword_fromText(sp, &D_00701270);
    textFiles_remove(sp);
    stageFiles_free();
    StaticDataBuffer_removeArchives(playerDataBuffer);
    MemoryManager_popGroup();
    D_00693ED0 = 0;
    *arg0 = &Scene_vtable;
    operator_delete(arg0);
}
