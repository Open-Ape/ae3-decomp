#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_get_allocator();
void string_Rep_M_destroy();

/* Drops the string's reference to its character data on destruction, freeing the data if no other string shares it. */
void string_destruct(void **arg0) {
    u8 sp[0x10];
    s32 temp_t6;
    void *temp_s0;

    temp_s0 = *arg0;
    string_get_allocator(sp, arg0);
    temp_t6 = M2C_FIELD(temp_s0, s32 *, -4);
    M2C_FIELD(temp_s0, s32 *, -4) = (s32) (temp_t6 - 1);
    if (temp_t6 <= 0) {
        string_Rep_M_destroy(temp_s0 - 0xC, sp);
    }
}
