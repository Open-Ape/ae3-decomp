#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                      /* extern */
M2C_UNK func_0010D608();                     /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A5608;

static inline __attribute__((always_inline)) void destroy(u8 *arg0, int release) {
    u8 *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void **, 0) = &D_006A5608;
    M2C_FIELD(var_s0, void **, 0x124) = (u8 *)&D_006A5608 + 0x6C;
    func_0010CE28(arg0 + 0x610);
    func_0010D608(var_s0 + 0x580);
    func_0010D608(var_s0 + 0x500);
    func_0010CE28(var_s0 + 0x420);
    func_00103CE8(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0048D618(u8 *arg0) {
    destroy(arg0, 0);
}

void func_0048D674(u8 *arg0) {
    destroy(arg0, 1);
}
