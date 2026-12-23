#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_0010D608();
M2C_UNK func_0041A3B0();
extern M2C_UNK boss_White_vtable;

static inline __attribute__((always_inline)) void destroy(u8 *arg0, int release) {
    u8 *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void **, 0) = &boss_White_vtable;
    M2C_FIELD(var_s0, void **, 0x124) = (u8 *)&boss_White_vtable + 0x6C;
    func_0010CE28(arg0 + 0x610);
    func_0010D608(var_s0 + 0x580);
    func_0010D608(var_s0 + 0x500);
    func_0010CE28(var_s0 + 0x420);
    boss_bossBase_destruct_base(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void boss_White_destruct(u8 *arg0) {
    destroy(arg0, 0);
}

void boss_White_delete(u8 *arg0) {
    destroy(arg0, 1);
}
