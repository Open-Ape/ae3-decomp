#include "common.h"
#include "m2c_macros.h"

s32 ExdbShockWaveParam_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Enters all rows of the table of shock waves into its map by name, so that they can be found. */
void ExdbShockWaveParam_addRowNames(M2C_UNK **arg0) {
    s32 i;
    s32 n;
    s32 v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbShockWaveParam_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, v, v);
    }
}
