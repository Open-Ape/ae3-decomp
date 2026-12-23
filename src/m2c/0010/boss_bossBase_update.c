#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104018();
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);

void boss_bossBase_update(void **arg0) {
    func_00104018(arg0);
    M2C_FIELD(*arg0, void (**)(void **), 0x34)(arg0);
}
