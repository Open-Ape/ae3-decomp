#include "common.h"

extern s128 *(*DebugPrimitive_BatchColor_vtable)(void *, s128 *);
extern s128 *(*DebugPrimitive_vtable)(void *, s128 *);

/* Writes the same color into each entry of an array, one for each corner of a debug shape. */
void debugDraw_fillColors(s128 *arg0, s128 arg1, s32 arg2) {
    s128 *var_a0;
    s32 var_a2;

    var_a0 = arg0;
    var_a2 = arg2;
    if (var_a2 > 0) {
        do {
            *var_a0 = arg1;
            var_a2 -= 1;
            var_a0 += 1;
        } while (var_a2 != 0);
    }
}
