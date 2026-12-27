#include "common.h"

typedef struct {
    u32 flags;
    s32 pad4;
    s32 pad8;
    s32 id;
    u8 rest[0xE8 - 0x10];
} Sg2Entry;

extern Sg2Entry D_0074B700[];

/* Tells whether a player still has at least one active voice, so that a finished player is freed only after its last
 * sound. */
s32 Sg2Slot_isOwnerSounding(s32 id) {
    s32 i;
    s32 found = 0;
    Sg2Entry *e = D_0074B700;

    for (i = 0; i < 0x30; i++, e++) {
        if ((e->flags & 1) && e->id == id) {
            found = 1;
            break;
        }
    }
    return found;
}
