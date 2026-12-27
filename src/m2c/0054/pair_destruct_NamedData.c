#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_Alloc_hider_destruct();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_destroy();

/* Frees the name in a temporary entry after it was added to the map from names to addresses (rows of exdb files,
 * layouts of the guide). */
void pair_destruct_NamedData(void **arg0) {
    u8 sp[0x10];
    s32 temp_t5;
    void *temp_t6;

    temp_t6 = *arg0;
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        string_Rep_M_destroy(temp_t6 - 0xC, sp);
    }
    allocator_destruct_Char(sp);
    string_Alloc_hider_destruct(arg0);
}
