#include "common.h"
#include "m2c_macros.h"

s32 Exdbarea_se_table_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Puts each row of the table of area sounds into the name map, so that it can be found; called at the end of loading. */
void Exdbarea_se_table_addRowNames(M2C_UNK **arg0) {
    s32 i;
    s32 count = exdb_getRowCount();
    for (i = 0; i < count; i++) {
        s32 entry = Exdbarea_se_table_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, entry, entry);
    }
}
