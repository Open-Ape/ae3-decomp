#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
M2C_UNK Layout_setFile();
M2C_UNK Layout_createSprites();
s32 *map_get_NamedData();
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructWithCString();
extern M2C_UNK D_006999A8;

/* Makes the picture of a guide from the loaded layout with the given name, in sprite layer 13. */
void *guide_createSign(s32 arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s2;
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = _Znwj(0x1C);
    var_s2 = (void *)(sp + 0x20);
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    string_constructWithCString(sp, var_s1, (sp + 0x10));
    Layout_setFile(var_s0, *map_get_NamedData(&D_006999A8, sp));
    Layout_createSprites(var_s0, 0xD);
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s2);
    allocator_destruct_Char(var_s2);
    allocator_destruct_base_Char(sp);
    return var_s0;
}
