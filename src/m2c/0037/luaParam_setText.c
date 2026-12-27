#include "common.h"
#include "m2c_macros.h"

/* The C++ find routine writes its iterator through the first argument and returns that address. */
typedef struct { void *node; } iterator;
void *_Znwj(u32);
s32 string_concat();
iterator *tree_find_LuaParam(void *, void *, const void *);
s32 *map_get_LuaParam(void *, const void *);
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructWithCString();
extern s32 *D_00745158;
extern M2C_UNK D_00745168;

/* Stores a text that a level script sets with lua_param under namespace and key; the first value stays. */
void luaParam_setText(s32 arg0, s32 arg1) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x60] __attribute__((aligned(16)));
    M2C_UNK *var_s3;
    s32 **var_s1;
    s32 **var_s2;
    s32 *temp_v0;
    s32 *var_s0;
    s32 var_s4;

    var_s4 = arg1;
    var_s0 = (void *)(sp + 0x10);
    var_s2 = &D_00745158;
    string_constructWithCString(var_s0, arg0, (sp + 0x20));
    var_s3 = (void *)(sp + 0x30);
    string_concat(sp, &D_00745168, var_s0);
    var_s1 = &D_00745158;
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x10) - 0xC, var_s3);
    allocator_destruct_Char(var_s3);
    allocator_destruct_base_Char(var_s0);
    tree_find_LuaParam((sp + 0x40), &D_00745158, sp);
    M2C_FIELD(sp, s32 **, 0x50) = D_00745158;
    if (M2C_FIELD(sp, s32 **, 0x40) == D_00745158) {
        var_s1 = (s32 **)map_get_LuaParam(&D_00745158, sp);
        temp_v0 = _Znwj(0x10);
        var_s0 = temp_v0;
        *temp_v0 = 1;
        string_constructWithCString(((u8 *)temp_v0 + 0xC), var_s4, var_s3);
        *var_s1 = var_s0;
    }
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s3);
    allocator_destruct_Char(var_s3);
    allocator_destruct_base_Char(sp);
}
