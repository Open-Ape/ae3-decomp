#include "common.h"
#include "placeholder.h"

extern u8 D_0072BFB4;
extern u8 *D_00744CD0;

extern "C" u8 *func_00362B08(void) {
    *(D_00744CD0 + FIELD(D_00744CD0, s32, -0xC)) = D_0072BFB4;
    return D_00744CD0;
}
