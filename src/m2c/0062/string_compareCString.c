#include "common.h"
#include "m2c_macros.h"

s32 memcmp();
s32 strlen();

/* Returns zero for a match with the null-terminated C string, a negative value if the string sorts earlier and a
 * positive value otherwise. */
s32 string_compareCString(void **arg0, s32 arg1) {
    s32 var_s0;
    s32 var_v0;
    void *temp_a0;
    void *var_s1;

    var_s0 = arg1;
    temp_a0 = *arg0;
    var_s1 = M2C_FIELD(temp_a0, void **, -0xC);
    var_v0 = memcmp(temp_a0, arg1, var_s1);
    if (var_v0 == 0) {
        var_v0 = var_s1 - strlen(var_s0);
    }
    return var_v0;
}
