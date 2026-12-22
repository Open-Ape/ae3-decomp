#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0042B21C();             /* extern */

typedef struct Vec { s32 *begin; s32 *end; } Vec;

s32 *func_004ED320(Vec *arg0, s32 *arg1) {
    s32 *next = arg1 + 1;
    if (next != arg0->end) {
        func_0042B21C(arg1, next, (u8 *)arg0->end - (u8 *)next);
    }
    arg0->end--;
    return arg1;
}
