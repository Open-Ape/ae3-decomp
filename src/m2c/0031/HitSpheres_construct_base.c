#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);

/* Copy for derived classes of the constructor that makes up to four empty spheres; nothing calls it. */
void HitSpheres_construct_base(void **arg0, u32 arg1) {
    u32 var_s1;
    u32 var_t5;
    void **var_s0;
    void **var_t6;
    void *temp_v0;

    var_t5 = 0;
    var_t6 = arg0;
    do {
        *var_t6 = NULL;
        var_t5 += 1;
        var_t6 += 1;
    } while (var_t5 < 4U);
    var_s1 = 0;
    if (arg1 != 0) {
        var_s0 = arg0;
        do {
            var_s1 += 1;
            temp_v0 = _Znwj(0x20);
            *var_s0 = temp_v0;
            M2C_FIELD(temp_v0, s128 *, 0) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
            var_s0 += 1;
        } while (var_s1 < arg1);
    }
}
