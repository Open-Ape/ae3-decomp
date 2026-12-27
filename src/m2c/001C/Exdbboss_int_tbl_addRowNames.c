#include "common.h"
#include "m2c_macros.h"

s32 Exdbboss_int_tbl_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Puts each row of the table of whole-number boss settings into the name map, so that it can be found by its name;
 * called once the rows are read. */
void Exdbboss_int_tbl_addRowNames(M2C_UNK **arg0) {
    s32 count = exdb_getRowCount();
    s32 i;
    for (i = 0; i < count; ++i) {
        s32 value = Exdbboss_int_tbl_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, value, value);
    }
}
