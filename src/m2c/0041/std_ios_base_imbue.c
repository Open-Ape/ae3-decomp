#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_locale_copy_construct();
void std_ios_base_M_call_callbacks();
M2C_UNK ***std_locale_assign();

/* Gives a stream another locale, tells its callbacks about it and returns the previous locale. */
s32 std_ios_base_imbue(s32 arg0, void *arg1, M2C_UNK ***arg2) {
    M2C_UNK ***var_s0;
    M2C_UNK ***var_s2;
    s32 var_s3;
    void *var_s1;

    var_s0 = arg1 + 0xA8;
    var_s1 = arg1;
    var_s2 = arg2;
    var_s3 = arg0;
    std_locale_copy_construct(arg0, var_s0);
    std_locale_assign(var_s0, var_s2);
    std_ios_base_M_call_callbacks(var_s1, 1);
    return var_s3;
}
