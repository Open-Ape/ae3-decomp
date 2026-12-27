#include "common.h"
#include "m2c_macros.h"

s32 Exdbvar_map_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters every row of the named settings of sound and traps into the name map, so that it can be found by name; called
 * once the rows are read. */
void Exdbvar_map_addRowNames(M2C_UNK **arg0) {
    s32 count = exdb_getRowCount();
    s32 i;
    for (i = 0; i < count; ++i) {
        s32 value = Exdbvar_map_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, value, value);
    }
}
