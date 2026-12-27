#include "common.h"
#include "m2c_macros.h"

s32 Exdbb_white_DragonParam_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters every row of the settings for the dragon of White into the name map, so that rows can be found by name;
 * called once the rows are read. */
void Exdbb_white_DragonParam_addRowNames(M2C_UNK **arg0) {
    s32 count = exdb_getRowCount();
    s32 i;
    for (i = 0; i < count; ++i) {
        s32 value = Exdbb_white_DragonParam_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, value, value);
    }
}
