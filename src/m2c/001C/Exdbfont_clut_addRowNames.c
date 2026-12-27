#include "common.h"
#include "m2c_macros.h"

s32 Exdbfont_clut_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Puts each row of the table of text colours into the name map, so that it can be found by its name; called once the
 * rows are read. */
void Exdbfont_clut_addRowNames(M2C_UNK **arg0) {
    s32 n;
    s32 i;
    s32 v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = Exdbfont_clut_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, v, v);
    }
}
