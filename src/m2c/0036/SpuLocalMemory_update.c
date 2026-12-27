#include "common.h"
#include "m2c_macros.h"

M2C_UNK SpuLocalMemory_loopOverRegions();
extern u8 D_006981B0;
extern M2C_UNK D_006981C4;

/* Shows the list of used sound memory while a debug switch is on; nothing in the program turns it on. */
void SpuLocalMemory_update(s32 arg0) {
    u8 var_s0;

    if (D_006981B0 != 0) {
        var_s0 = 1;
        SpuLocalMemory_print();
    } else {
        var_s0 = 0;
    }
    if (M2C_FIELD(&D_006981C4, u8 *, 1) != var_s0) {
        SpuLocalMemory_loopOverRegions(arg0);
    }
    M2C_FIELD(&D_006981C4, u8 *, 1) = var_s0;
}
