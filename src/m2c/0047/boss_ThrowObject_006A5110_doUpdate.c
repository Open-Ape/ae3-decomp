#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0047F048();
struct Entry *func_0047EB04(s32);

void boss_ThrowObject_006A5110_doUpdate(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) == 1) {
        func_0047F048(arg0);
    }
}
