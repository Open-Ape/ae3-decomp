#include "common.h"
#include "m2c_macros.h"

void *Exdbvar_map_findRow();
M2C_UNK Octaword_fromText();

/* Reads a setting that is a whole number from sound_config.exdb; not used. */
s32 SoundConfig_getInteger(s32 arg0, M2C_UNK *arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = SoundConfig_getTable();
    Octaword_fromText(sp, arg1);
    return M2C_FIELD(Exdbvar_map_findRow(temp_s1, sp), s32 *, 0x44);
}
