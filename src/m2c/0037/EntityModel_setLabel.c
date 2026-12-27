#include "common.h"
#include "m2c_macros.h"
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_M_mutate();
void string_constructWithCString();
struct String;
struct String *string_assign(void *, const void *);
void string_Rep_M_destroy();

/* Replaces the text that the debug display shows at the model; nobody calls it. */
void EntityModel_setLabel(M2C_UNK *arg0, M2C_UNK *arg1) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_a0;
    void *var_s0;
    M2C_UNK *var_s1;
    void *var_s2;
    s32 temp_t5;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_a0 = *(void **)arg0;
    var_s2 = (sp + 0x20);
    string_M_mutate(temp_a0 + 0x1AC, 0, M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x1AC), s32 *, -0xC), 0);
    var_s0 = *(void **)var_s0;
    string_constructWithCString(sp, var_s1, (sp + 0x10));
    var_s0 += 0x1AC;
    string_assign(var_s0, sp);
    s32 str = M2C_FIELD(sp, s32 *, 0);
    temp_t5 = M2C_FIELD(str, s32 *, -4);
    M2C_FIELD(str, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        string_Rep_M_destroy((u8 *)str - 0xC, var_s2);
    }
    allocator_destruct_Char(var_s2);
    allocator_destruct_base_Char(sp);
}
