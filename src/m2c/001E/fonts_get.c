#include "common.h"

s32 *FontMap_get(void *, s32);
extern void *D_0063F96C;

/* Gives a loaded font by its file name; a missing one would be entered as 0; nothing calls it. */
s32 fonts_get(s32 arg0) {
    return *FontMap_get(D_0063F96C + 4, arg0);
}
