#ifndef GAME_TEXT_TAG_HANDLER_H
#define GAME_TEXT_TAG_HANDLER_H

#include "game/types.h"

/* Table of virtual functions: TagHandler_vtable.A derived class
 * begins with TagHandler_FIELDS. */
#define TagHandler_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    void *unknown_4;                    /* 0x04 */ \
    u8 pad08[0x10 - 0x8]; \
    SimdOctaword name;                  /* 0x10 */

typedef struct TagHandler {
    TagHandler_FIELDS
} TagHandler;

#endif
