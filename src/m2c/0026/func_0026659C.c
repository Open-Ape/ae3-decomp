#include "common.h"

s32 func_00512970(void *, f32);                             /* extern */
extern s32 D_006496D8;

s32 func_0026659C(f32 argf0) {
    if (D_006496D8 != 0) {
        return func_00512970(D_006496D8 + 0x4C, argf0);
    }
    return 0;
}
