#include "common.h"
#include "m2c_macros.h"

void *operator_new();
M2C_UNK DrawList_addTextureGroup();
M2C_UNK DrawListTable_construct();
extern void *D_006AF340;

/* Adds another group of textures to a list that was opened already in this frame. */
void drawList_addMoreTextures(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    if (D_006AF340 == NULL) {
        temp_v0 = operator_new(0x464);
        DrawListTable_construct(temp_v0);
        D_006AF340 = temp_v0;
    }
    DrawList_addTextureGroup(D_006AF340 + (arg0 << 5), arg1, arg2);
}
