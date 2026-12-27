#include "common.h"
#include "m2c_macros.h"

void operator_delete(M2C_UNK **arg0);

/* Releases the stream's callback list, freeing only records that no other stream still uses. */
void std_ios_base_M_dispose_callbacks(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **var_a0;
    s32 temp_t6;
    s32 temp_t6_2;

    var_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0xC);
    if (var_a0 != NULL) {
        temp_t6 = M2C_FIELD(var_a0, s32 *, 0xC);
        M2C_FIELD(var_a0, s32 *, 0xC) = (s32) (temp_t6 - 1);
        if (temp_t6 == 0) {
loop_2:
            temp_s0 = *var_a0;
            operator_delete(var_a0);
            var_a0 = temp_s0;
            if (temp_s0 != NULL) {
                temp_t6_2 = M2C_FIELD(temp_s0, s32 *, 0xC);
                M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) (temp_t6_2 - 1);
                if (temp_t6_2 == 0) {
                    goto loop_2;
                }
            }
        }
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0xC) = NULL;
}
