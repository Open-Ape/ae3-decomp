#include "common.h"
#include "m2c_macros.h"

s32 ExdbMonkeyMotionConfig_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters all rows of the table of monkey motions into its map by name, so that they can be found; called once the rows
 * are read. */
void ExdbMonkeyMotionConfig_addRowNames(M2C_UNK **arg0) {
    s32 count = exdb_getRowCount();
    s32 i;
    for (i = 0; i < count; ++i) {
        s32 value = ExdbMonkeyMotionConfig_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, value, value);
    }
}
