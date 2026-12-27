#include "common.h"
#include "m2c_macros.h"

void *Exdbvar_map_findRow();
M2C_UNK Octaword_fromText();

/* Reads a setting that is a whole number from trap_config.exdb, for example the number of frames after which the
 * double ring of the phone repeats. */
s32 TrapConfig_getInteger(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = TrapConfig_getTable();
    Octaword_fromText(sp, arg1);
    return M2C_FIELD(Exdbvar_map_findRow(temp_s1, sp), s32 *, 0x44);
}
