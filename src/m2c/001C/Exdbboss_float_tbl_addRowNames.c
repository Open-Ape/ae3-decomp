#include "common.h"
#include "m2c_macros.h"

s32 Exdbboss_float_tbl_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters every row of the values for the number lists of the bosses into the name map; called once the rows are read. */
void Exdbboss_float_tbl_addRowNames(M2C_UNK **arg0) {
    s32 count = exdb_getRowCount();
    s32 i;
    for (i = 0; i < count; ++i) {
        s32 value = Exdbboss_float_tbl_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, value, value);
    }
}
