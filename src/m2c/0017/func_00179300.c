#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_0020B3B8();                  /* extern */
M2C_UNK func_0020D160();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A6A70;

void func_00179300(M2C_UNK **arg0) {
    u8 *var_s0;

    var_s0 = (u8 *)arg0;
    *(M2C_UNK **)var_s0 = &D_006A6A70;
    func_0020D160((u8 *)arg0 + 0x8C8);
    func_0017CD94(var_s0 + 0x2D0);
    func_0017CD94(var_s0 + 0x278);
    func_0020B3B8(var_s0 + 0x168);
    func_0020B3B8(var_s0 + 0x160);
    func_0041A3B0(var_s0);
}
