#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base();
M2C_UNK func_0010CE28();
M2C_UNK func_0041A3B0();
extern M2C_UNK *D_006A3280;
extern M2C_UNK boss_Fart_vtable;

static inline __attribute__((always_inline)) void destroy(u8 *arg0, int release) {
    *(void **)(arg0 + 0x270) = &D_006A3280;
    *(void **)(arg0 + 0) = &boss_Fart_vtable;
    *(void **)(arg0 + 0x220) = &D_006A3280;
    func_0010CE28(arg0 + 0x140);
    boss_bossBase_destruct_base(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void boss_Fart_destruct(u8 *arg0) {
    destroy(arg0, 0);
}

void boss_Fart_delete(u8 *arg0) {
    destroy(arg0, 1);
}
