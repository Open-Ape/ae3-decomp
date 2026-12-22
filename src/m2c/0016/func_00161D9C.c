#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00161ED0();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void func_001661EC(M2C_UNK **arg0);                 /* static */
extern M2C_UNK D_006A5E68;

void func_00161D9C(M2C_UNK **arg0) {
    *arg0 = &D_006A5E68;
    func_00161ED0(arg0);
    func_001661EC(arg0);
    func_0041A3B0(arg0);
}
