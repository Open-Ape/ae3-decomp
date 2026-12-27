#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Ipicture_close();
extern M2C_UNK D_0063F1B0;

/* Closes both picture decoders during base object teardown. */
void PictureShow_destruct_base(void) {
    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
loop_1:
    temp_a0 = (u8 *)&D_0063F1B0 + (var_s0 * 0x18);
    var_s0 += 1;
    Ipicture_close(temp_a0);
    if (var_s0 < 2) {
        goto loop_1;
    }
    return;
}
