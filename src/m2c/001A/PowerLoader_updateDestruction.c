#include "common.h"
#include "m2c_macros.h"

M2C_UNK LoosePart_update();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Updates the destruction timer and all 19 breakaway parts each frame during destruction. */
s32 PowerLoader_updateDestruction(void *arg0) {
    s32 var_s1;
    void **temp_a0;
    void *temp_a0_2;

    var_s1 = 0;
    temp_a0 = M2C_FIELD(arg0, void ***, 0x608);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x608);
loop_1:
    temp_a0_2 = arg0 + (var_s1 * 0x1E0);
    var_s1 += 1;
    LoosePart_update(temp_a0_2 + 0xBE0);
    if (var_s1 < 0x13) {
        goto loop_1;
    }
    return 0;
}
