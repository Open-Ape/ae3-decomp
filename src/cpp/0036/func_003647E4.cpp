#include "common.h"
#include "placeholder.h"

extern u8 D_0072BFB4;
extern u8 *D_00744D48;

extern "C" u8 *func_003647E4(void) {
    *(D_00744D48 + FIELD(D_00744D48, s32, -0xC)) = D_0072BFB4;
    return D_00744D48;
}
