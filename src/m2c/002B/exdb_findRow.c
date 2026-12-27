#include "common.h"
#include "m2c_macros.h"

/* The C++ find routine writes its iterator through the first argument and returns that address. */
typedef struct { void *node; } iterator;
iterator *tree_find_NamedData(void *, void *, const void *);
s32 *map_get_NamedData(void *, const void *);
void allocator_destruct_base_Char(void *);
void allocator_destruct_Char(void *);
void string_Rep_M_dispose(s32, void *);
void string_constructWithCString(void *, s32, void *);
extern M2C_UNK D_007406E8;

/* Returns the row of the open exdb file with a given name; an absent name is entered with 0. Nothing calls it. */
s32 exdb_findRow(s32 arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 temp_s0;

    string_constructWithCString(sp, arg0, (sp + 0x10));
    tree_find_NamedData((sp + 0x20), &D_007406E8, sp);
    temp_s0 = *map_get_NamedData(&D_007406E8, sp);
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x10));
    allocator_destruct_Char((sp + 0x10));
    allocator_destruct_base_Char(sp);
    return temp_s0;
}
