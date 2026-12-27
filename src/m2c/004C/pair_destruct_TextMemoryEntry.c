#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_Alloc_hider_destruct();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_destroy();

/* Releases the name string when an address and name pair is destroyed. */
void pair_destruct_TextMemoryEntry(void *arg0) {
    u8 sp[0x10];
    s32 temp_t5;
    void *temp_t6;

    void **p = (void **)((u8 *)arg0 + 4);
    temp_t6 = *p;
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        string_Rep_M_destroy(temp_t6 - 0xC, sp);
    }
    allocator_destruct_Char(sp);
    string_Alloc_hider_destruct(p);
}
