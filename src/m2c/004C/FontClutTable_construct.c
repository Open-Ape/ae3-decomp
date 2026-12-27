#include "common.h"

s32 Exdbfont_clut_getTypeName();
s32 configPool_findTable(s32, s32);

/* Finds the table of the text colors by its file name and keeps the pointer to it; used while the text colors are
 * loaded. */
void FontClutTable_construct(s32 *arg0, s32 arg1) {
    *arg0 = configPool_findTable(arg1, Exdbfont_clut_getTypeName());
}
