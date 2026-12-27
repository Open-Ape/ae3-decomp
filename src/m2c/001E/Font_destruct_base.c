#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(s32);
M2C_UNK LetterSpriteLists_destruct(s32);
M2C_UNK FontPageVector_destruct_base(s32);
M2C_UNK FontPageVector_destroyPages(s32, s32, M2C_UNK);
M2C_UNK allocator_destruct_base_Char(M2C_UNK *);
M2C_UNK allocator_destruct_Char(M2C_UNK *);
M2C_UNK string_Rep_M_dispose(M2C_UNK *, M2C_UNK *);

/* Deletes the parts of a font; copy for derived classes, which nothing calls. */
void Font_destruct_base(void *arg0) {
#ifdef VERSION_SCPS_15096
    const int nameOffset = 0x28;
#else
    const int nameOffset = 0x2C;
#endif
    u8 sp[0x10];
    M2C_UNK *var_s2;
    s32 var_s0;
    s32 var_s3;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = arg0 + nameOffset;
    var_s3 = arg0 + 0x10;
    var_s0 = M2C_FIELD(arg0, s32 *, 0);
    if (var_s0 != 0) {
        LetterSpriteLists_destruct(var_s0);
        operator_delete(var_s0);
    }
    string_Rep_M_dispose(M2C_FIELD(var_s1, s32 *, nameOffset) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(var_s2);
    FontPageVector_destroyPages(M2C_FIELD(var_s1, s32 *, 0x10), M2C_FIELD(var_s1, s32 *, 0x14), 0);
    FontPageVector_destruct_base(var_s3);
}
