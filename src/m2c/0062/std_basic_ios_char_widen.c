#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_throw_bad_cast();

/* Converts a plain character to the character type of the stream, for example the space that fills up a field. */
s8 std_basic_ios_char_widen(void *arg0, s8 arg1) {
    s8 var_s1;
    void **var_a0;
    void *var_s0;

    var_s0 = arg0;
    var_a0 = M2C_FIELD(arg0, void ***, 0xC8);
    var_s1 = arg1;
    if (var_a0 != NULL) {
        goto block_2;
    }
    std_throw_bad_cast();
    var_a0 = M2C_FIELD(var_s0, void ***, 0xC8);
block_2:
    return M2C_FIELD(*var_a0, s32 (**)(void **, s8), 0x28)(var_a0, var_s1);
}
