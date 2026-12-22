#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004CC7BC();                   /* extern */
extern M2C_UNK D_0073A0E4;

void func_001EA60C(void) {
    u8 *var_s0;

    var_s0 = (u8 *)&D_0073A0E4;
    func_004CC7BC(var_s0);
    func_004CC7BC(var_s0 + 0x20);
    func_004CC7BC(var_s0 + 0x40);
    func_004CC7BC(var_s0 + 0x60);
    func_004CC7BC(var_s0 + 0x80);
    func_004CC7BC(var_s0 + 0xA0);
}
