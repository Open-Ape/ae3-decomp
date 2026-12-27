#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 values;
    s32 counts;
} CountTable;

/* Returns the address of the GS settings for a texture of a drawing state and counts its use; only used ones are
 * filled in before drawing. */
s32 GsStateEntry_useTexture(CountTable *t, s32 i) {
    ((s32 *)t->counts)[i]++;
    return ((s32 *)t->values)[i];
}
