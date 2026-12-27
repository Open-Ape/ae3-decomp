#include "common.h"
#include "m2c_macros.h"

void *Exdbvar_map_findRow();
M2C_UNK Octaword_fromText();
s32 TrapConfig_getTable();

/* Reads a setting that is a number with a fraction from trap_config.exdb, for example how far the roller handle can be
 * turned. */
f32 TrapConfig_getNumber(s32 arg0, M2C_UNK *arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = TrapConfig_getTable();
    Octaword_fromText(sp, arg1);
    return M2C_FIELD(Exdbvar_map_findRow(temp_s1, sp), f32 *, 0x40);
}
