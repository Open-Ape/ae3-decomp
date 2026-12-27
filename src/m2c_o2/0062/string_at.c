#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_throw_out_of_range(M2C_UNK *);
extern M2C_UNK D_00729068;

/* Gives access to one character of a string and throws out_of_range if the index is not smaller than the length. */
void *string_at(void **arg0, u32 arg1) {
    if (arg1 >= (u32) M2C_FIELD(*arg0, u32 *, -0xC)) {
        std_throw_out_of_range(&D_00729068);
    }
    string_M_leak(arg0);
    return *arg0 + arg1;
}
