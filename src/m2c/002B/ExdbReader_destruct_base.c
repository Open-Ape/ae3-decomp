#include "common.h"
#include "m2c_macros.h"

M2C_UNK vector_destroyPointers_String(s32, s32, M2C_UNK);
M2C_UNK StringVector_free(s32, s32);
M2C_UNK tree_clear_ExdbColumn(s32);
M2C_UNK tree_clear_NamedData(s32);
M2C_UNK vector_free_ExdbColumn(s32, s32);
M2C_UNK tree_freeHeader_ExdbColumn(s32);
M2C_UNK tree_freeHeader_NamedData(s32);
M2C_UNK allocator_destruct_base_Char(s32 *);
M2C_UNK allocator_destruct_Char(M2C_UNK *);
M2C_UNK string_Rep_M_dispose(void *, M2C_UNK *);

/* Frees the lists and maps of a reader for exdb files; copy for derived classes, which nothing calls. */
void ExdbReader_destruct_base(void *arg0) {
    u8 sp[0x10];
    s32 *var_s3;
    s32 temp_a0;
    s32 temp_t7;
    s32 var_s1;
    s32 var_s2;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg0 + 0x40;
    var_s2 = arg0 + 0x34;
    tree_clear_NamedData(var_s1);
    var_s3 = var_s0 + 0x18;
    tree_freeHeader_NamedData(var_s1);
    tree_clear_ExdbColumn(var_s2);
    tree_freeHeader_ExdbColumn(var_s2);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x28);
    vector_free_ExdbColumn(temp_t7, (s32) (M2C_FIELD(var_s0, s32 *, 0x30) - temp_t7) >> 2);
    string_Rep_M_dispose(M2C_FIELD(var_s0, s32 *, 0x18) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(var_s3);
    vector_destroyPointers_String(M2C_FIELD(var_s0, s32 *, 0xC), M2C_FIELD(var_s0, s32 *, 0x10), 0);
    temp_a0 = M2C_FIELD(var_s0, s32 *, 0xC);
    StringVector_free(temp_a0, (s32) (M2C_FIELD(var_s0, s32 *, 0x14) - temp_a0) >> 2);
}
