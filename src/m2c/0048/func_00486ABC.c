#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A52D8;

void func_00486ABC(u8 *arg0) {
    u8 *var_s0;

    var_s0 = arg0;
    *(void **)var_s0 = &D_006A52D8;
    func_0010CE28(arg0 + 0x4C0);
    func_0010CE28(var_s0 + 0x3E0);
    func_0010CE28(var_s0 + 0x300);
    func_0010CE28(var_s0 + 0x220);
    func_0010CE28(var_s0 + 0x140);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
