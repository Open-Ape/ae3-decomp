#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378B88();                         /* extern */
M2C_UNK func_0041A3B0();                         /* extern */
M2C_UNK func_004DB5F0();                      /* extern */
M2C_UNK func_004DB784();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006ADB78;
extern M2C_UNK D_006ADC78;

void func_004DBD54(void *arg0) {
    s32 var_s0;
    void *var_s1;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADB78;
    var_s0 = M2C_FIELD(arg0, s32 *, 0x434);
    if (var_s0 != 0) {
        func_00378B88(var_s0);
        func_0041A3B0(var_s0);
    }
    M2C_FIELD(var_s1, M2C_UNK **, 0x460) = &D_006ADC78;
    func_004DB5F0(var_s1 + 0x7A0);
    M2C_FIELD(var_s1, M2C_UNK **, 0x460) = &D_006A32A8;
    func_004DB784(var_s1 + 0x58);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0((s32) var_s1);
}
