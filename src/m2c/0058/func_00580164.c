#include "common.h"

extern s32 D_00697060;
extern s32 D_0069706C;

s32 func_00580164(void) {
    s32 var_v0;

    if (D_0069706C >= 0) {
        var_v0 = D_00697060 + (D_0069706C << 8);
    } else {
        var_v0 = 0;
    }
    return var_v0 != 0;
}
