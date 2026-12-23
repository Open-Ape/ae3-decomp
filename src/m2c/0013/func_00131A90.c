#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK func_00428C70(s32, s32);

void func_00131A90(void *arg0) {
    func_00428C70(M2C_FIELD(arg0, s32 *, 0xC), D_006A59F8->frames);
}
