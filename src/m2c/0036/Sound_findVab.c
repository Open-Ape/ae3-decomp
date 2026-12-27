#include "common.h"
#include "m2c_macros.h"
int tasks_getRoot();
void * CTask_findPathString();
s32 SHandle_h2p();
s32 string_concat();
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructWithCString();
extern M2C_UNK D_007140C8;

/* Finds a loaded set of instruments by its name, so that it is not loaded twice; gives the empty handle if there is
 * none. */
s32 *Sound_findVab(s32 arg0, M2C_UNK *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK *temp_a2;
    M2C_UNK *var_s1;
    s32 *var_s0;

    var_s1 = arg1;
    var_s0 = (s32 *)(sp + 0x10);
    string_constructWithCString(var_s0, &D_007140C8, (sp + 0x20));

    temp_a2 = var_s1;
    var_s1 = (M2C_UNK *)(sp + 0x30);
    string_concat(sp, var_s0, temp_a2);
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x10) - 0xC, var_s1);
    /* matching device: preserve the block boundary before allocator cleanup. */
    while (0) {}
    allocator_destruct_Char(var_s1);
    allocator_destruct_base_Char(var_s0);
    {
        /* matching device: stage the value before releasing s0. */
        register __typeof__(var_s0) staged asm("s0") = CTask_findPathString(SHandle_h2p(tasks_getRoot()), sp);
        __asm__("" : "+r"(staged));
        var_s0 = staged;
    }
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s1);
    allocator_destruct_Char(var_s1);
    allocator_destruct_base_Char(sp);
    return var_s0;
}
