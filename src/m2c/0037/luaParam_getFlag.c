#include "common.h"
#include "m2c_macros.h"

/* The C++ find routine writes its iterator through the first argument and returns that address. */
typedef struct { void *node; } iterator;
s32 string_concat();
iterator *tree_find_LuaParam(void *, void *, const void *);
s32 *map_get_LuaParam(void *, const void *);
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructWithCString();
extern s32 D_00745158;
extern M2C_UNK D_00745168;

/* Reads a yes or no that the level script has set for this object; no if there is none. */
u8 luaParam_getFlag(s32 arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x60] __attribute__((aligned(16)));
    u8 temp_s0;
    u8 var_v0;

    string_constructWithCString((sp + 0x10), arg0, (sp + 0x20));
    string_concat(sp, &D_00745168, (sp + 0x10));
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x10) - 0xC, (sp + 0x30));
    allocator_destruct_Char((sp + 0x30));
    allocator_destruct_base_Char((sp + 0x10));
    tree_find_LuaParam((sp + 0x40), &D_00745158, sp);
    M2C_FIELD(sp, s32 *, 0x50) = D_00745158;
    if (M2C_FIELD(sp, s32 *, 0x40) != D_00745158) {
        temp_s0 = M2C_FIELD((void *)*map_get_LuaParam(&D_00745158, sp), u8 *, 8);
        string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x30));
        allocator_destruct_Char((sp + 0x30));
        allocator_destruct_base_Char(sp);
        var_v0 = temp_s0;
    } else {
        string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x30));
        allocator_destruct_Char((sp + 0x30));
        allocator_destruct_base_Char(sp);
        var_v0 = 0;
    }
    return var_v0;
}
