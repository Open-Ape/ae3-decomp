#include "common.h"
#include "m2c_macros.h"

void VramBlock_insertBefore(void *, s32, void *);
void *I3dRender_takeVramBlock(void *, void *);
void I3dRender_returnVramBlock(void *, void *);

/* Forgets all textures in the video memory and makes it one large free block; called at the start of every frame. */
s32 I3dRender_freeTextureMemory(void *arg0) {
    void *temp_v0;
    void *var_a1;
    void *var_s0;
    void *var_s2;
    void *var_s1;

    var_s2 = (u8 *)arg0 + 0x6868;
    var_a1 = M2C_FIELD(arg0, void **, 0x6874);
    var_s1 = arg0;
    if (var_a1 == var_s2) {
        goto block_2;
    }
loop_1:
    var_s0 = M2C_FIELD(var_a1, void **, 0xC);
    I3dRender_returnVramBlock(var_s1, var_a1);
    var_a1 = var_s0;
    if (var_s0 != var_s2) {
        goto loop_1;
    }
block_2:
    temp_v0 = I3dRender_takeVramBlock(var_s1, var_a1);
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0x2C) = M2C_FIELD(var_s1, s32 *, 0x28);
    M2C_FIELD(temp_v0, s32 *, 0x20) = 1;
    VramBlock_insertBefore(temp_v0, 0, var_s2);
    VramBlock_insertBefore(var_s0, 1, var_s2);
    M2C_FIELD(var_s1, s32 *, 0x709C) = M2C_FIELD(var_s1, s32 *, 0x28);
    return 0;
}
