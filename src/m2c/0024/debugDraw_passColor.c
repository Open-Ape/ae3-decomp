#include "common.h"

extern s128 *(*DebugPrimitive_BatchColor_vtable)(void *, s128 *);
extern s128 *(*DebugPrimitive_vtable)(void *, s128 *);

/* Gives back the color as it is; probably the place of a conversion that is not needed in this version. */
s128 debugDraw_passColor(s128 arg0) {
    return arg0;
}
