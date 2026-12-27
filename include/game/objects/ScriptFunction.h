#ifndef GAME_OBJECTS_SCRIPTFUNCTION_H
#define GAME_OBJECTS_SCRIPTFUNCTION_H

#include "game/types.h"

/* Table of virtual functions: ScriptFunction_vtable.A derived class
 * begins with ScriptFunction_FIELDS. */
#define ScriptFunction_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    char *unknown_4;                    /* 0x04 */ \
    u8 pad08[0x9 - 0x8]; \
    s8 unknown_9;                       /* 0x09 */ \
    u8 pad0A[0x1C - 0xA]; \
    s32 unknown_1C;                     /* 0x1C */ \
    SimdVector unknown_20;              /* 0x20 */

typedef struct ScriptFunction {
    ScriptFunction_FIELDS
} ScriptFunction;

#endif
