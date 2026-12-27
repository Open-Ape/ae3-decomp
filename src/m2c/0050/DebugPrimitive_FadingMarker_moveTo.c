#include "common.h"
#include "m2c_macros.h"

void *DebugPrimitive_FadingMarker_assign();
extern M2C_UNK DebugPrimitive_FadingMarker_vtable;

typedef struct S506 { void *vt; u8 f4; u8 f5; u8 f6; } S506;
/* Copies the marker to a new place in the queue, because the usual shapes before it have been removed after drawing. */
void *DebugPrimitive_FadingMarker_moveTo(void *arg0, S506 *arg1) {
    if (arg1 != NULL) {
        arg1->f4 = 1;
        arg1->f5 = 1;
        arg1->f6 = 0;
        arg1->vt = &DebugPrimitive_FadingMarker_vtable;
        DebugPrimitive_FadingMarker_assign(arg1, arg0);
        return arg1;
    }
    return NULL;
}
