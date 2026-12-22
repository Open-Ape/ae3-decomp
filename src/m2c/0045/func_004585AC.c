#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00111C04();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A4068;

void func_004585AC(M2C_UNK **arg0) {
    *arg0 = &D_006A4068;
    func_00111C04(arg0);
    func_0041A3B0(arg0);
}
