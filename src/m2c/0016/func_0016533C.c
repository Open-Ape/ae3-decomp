#include "common.h"

void *func_00164AFC(s32);                           /* extern */
extern s32 **D_0063D570;

void *func_0016533C(u16 *arg0) {
    void *var_v0;

    if (func_001651E4(arg0) != 0) {
        var_v0 = func_00164C7C(D_0063D570, *arg0);
    } else {
        var_v0 = func_00164AFC((s32) D_0063D570);
    }
    return var_v0 + 0xC8;
}
