#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004D6118();                   /* extern */
extern M2C_UNK D_006DEE70;
extern s8 D_0072D3C8;
extern M2C_UNK D_00772030;
extern M2C_UNK D_006DEE70;

void func_00208134(void) {
    typedef struct { s128 data[2]; } Pair;
    u8 scratch[32];
    s8 *var_s0;

    var_s0 = &D_0072D3C8;
    if (D_0072D3C8 == 0) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    *(Pair *)&D_00772030 = *(Pair *)&D_006DEE70;
}
