#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0046C3A0();
M2C_UNK func_0046C578();
M2C_UNK func_0046C640();
M2C_UNK func_0046C708();
M2C_UNK func_0046C7CC();

void boss_LightCtrl_doUpdate(void *arg0) {
    u32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, u32 *, 0x58);
    switch (temp_t6) {
    case 0:
    case 2:
    case 4:
        break;
    case 1:
        func_0046C578(arg0);
        break;
    case 3:
        func_0046C640(arg0);
        break;
    case 5:
        func_0046C708(arg0);
        break;
    case 6:
        func_0046C7CC(arg0);
        break;
    }
    func_0046C3A0(arg0);
}
