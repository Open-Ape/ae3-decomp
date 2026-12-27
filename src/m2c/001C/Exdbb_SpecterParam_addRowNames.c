#include "common.h"
#include "m2c_macros.h"

s32 Exdbb_SpecterParam_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters every row of the settings for the boss Specter into the name map, so that rows can be found by name; called
 * once the rows are read. */
void Exdbb_SpecterParam_addRowNames(M2C_UNK **arg0) {
    s32 i;
    s32 count = exdb_getRowCount();
    for (i = 0; i < count; i++) {
        s32 entry = Exdbb_SpecterParam_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, entry, entry);
    }
}
