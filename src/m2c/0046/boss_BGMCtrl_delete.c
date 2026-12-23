#include "common.h"
#include "m2c_macros.h"

M2C_UNK boss_bossBase_destruct_base(M2C_UNK **);
M2C_UNK func_00203244(M2C_UNK);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK boss_BGMCtrl_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &boss_BGMCtrl_vtable;
    func_00203244(0);
    boss_bossBase_destruct_base(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void boss_BGMCtrl_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void boss_BGMCtrl_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
