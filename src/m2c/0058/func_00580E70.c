#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_00323730();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_00580FC4();                     /* static */
extern M2C_UNK D_006B1BA0;

void func_00580E70(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B1BA0;
    func_00165220((u8 *)arg0 + 0x3C);
    func_00580FC4((u8 *)var_s0 + 0x30);
    func_00323730(var_s0);
    func_0041A3B0(var_s0);
    return;
}
