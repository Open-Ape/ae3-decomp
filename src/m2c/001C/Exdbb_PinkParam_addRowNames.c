#include "common.h"
#include "m2c_macros.h"

s32 Exdbb_PinkParam_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters every row of the settings for the boss Pink into the name map, so that rows can be found by name; called once
 * the rows are read. */
void Exdbb_PinkParam_addRowNames(M2C_UNK **arg0) {
    s32 i;
    s32 count = exdb_getRowCount();
    for (i = 0; i < count; i++) {
        s32 entry = Exdbb_PinkParam_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, entry, entry);
    }
}
