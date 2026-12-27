#include "common.h"
#include "m2c_macros.h"

extern s32 (*DebugPrimitive_vtable)(M2C_UNK **, s32);
extern s32 (*DebugPrimitive_Cylinder_vtable)(M2C_UNK **, s32);

/* Tells the ring where a handler keeps the pointers to its neighbours. */
s32 DemoChunkHandlerRing_getLink(s32 arg0, s32 arg1) {
    return arg1 + 4;
}
