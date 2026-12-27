#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Asks the inner action about a hit and notes it as long as the outlaw still has revolvers to lose. */
s32 monkey_OutlawProcess_onHit(void *arg0, s32 arg1, void *arg2) {
    s32 var_t6;
    s32 var_v0;
    void **temp_t7;

    var_v0 = 0;
    var_t6 = 1;
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        var_v0 = M2C_FIELD(*temp_t7, s32 (**)(void **), 8)(temp_t7);
        var_t6 = 0;
        if (var_v0 != 3) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x80) != 0;
        }
    }
    if (var_t6 != 0) {
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0);
        M2C_FIELD(arg0, s8 *, 0x20) = 1;
        M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(arg2, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x60) = (s128) M2C_FIELD(arg2, s128 *, 0x30);
        M2C_FIELD(arg0, s128 *, 0x70) = (s128) M2C_FIELD(arg2, s128 *, 0x40);
    }
    return var_v0;
}
