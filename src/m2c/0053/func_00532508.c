#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00319834();                         /* extern */
M2C_UNK func_004D9A50();                      /* extern */

typedef struct {
    u8 pad0[0x60];
    s32 f60;
    u8 f64[2][0x18];
    u8 pad94[8];
    s8 f9C;
    u8 pad9D[7];
    s32 fA4;
    s32 fA8;
    s32 fAC;
} S532508;

void func_00532508(S532508 *arg0, s32 arg1) {
    s32 var_s0;
    u8 *var_s2;

    var_s2 = arg0->f64[0];
    func_004D9A50(arg0);
    arg0->f60 = arg1;
    var_s0 = 1;
    do {
        var_s0 -= 1;
        func_00319834(var_s2);
        var_s2 += 0x18;
    } while (var_s0 != -1);
    arg0->f9C = 0;
    arg0->fA4 = 0;
    arg0->fA8 = 0;
    arg0->fAC = 0;
}
