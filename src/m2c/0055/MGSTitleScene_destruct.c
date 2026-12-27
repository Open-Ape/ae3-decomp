#include "common.h"
#include "m2c_macros.h"

M2C_UNK textFiles_remove(s128 *);
M2C_UNK StaticDataBuffer_removeArchives(s32);
M2C_UNK stageFiles_free();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Octaword_fromText(s128 *, s8 *);
M2C_UNK MemoryManager_popGroup();
extern s32 playerDataBuffer;
extern s32 D_00693ED0;
extern M2C_UNK Scene_vtable;
extern M2C_UNK MGSTitleScene_vtable;
extern s8 D_00701270;

/* Frees the texts, files and memory group of the title screen. */
void MGSTitleScene_destruct(M2C_UNK **arg0) {
    u8 sp[0x20];
    *arg0 = &MGSTitleScene_vtable;
    Octaword_fromText(sp, &D_00701270);
    textFiles_remove(sp);
    stageFiles_free();
    StaticDataBuffer_removeArchives(playerDataBuffer);
    MemoryManager_popGroup();
    D_00693ED0 = 0;
    *arg0 = &Scene_vtable;
}
