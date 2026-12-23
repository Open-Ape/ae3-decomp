#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010D0CC(void *, void *);

void boss_ShildSp_doPreDraw(void **arg0) {
    u8 sp[64];
    M2C_FIELD(*arg0, void (**)(void *, void **), 0x2C)(sp, arg0);
    func_0010D0CC(arg0 + 76, sp);
}
