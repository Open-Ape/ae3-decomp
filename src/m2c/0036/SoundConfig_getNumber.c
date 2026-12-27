#include "common.h"
#include "m2c_macros.h"

void *Exdbvar_map_findRow();
M2C_UNK Octaword_fromText();
s32 SoundConfig_getTable();

/* Reads a setting that is a number with a fraction from sound_config.exdb, for example a volume or the seconds of a
 * fade. */
f32 SoundConfig_getNumber(s32 arg0, u8 *arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = SoundConfig_getTable();
    Octaword_fromText(sp, arg1);
    return M2C_FIELD(Exdbvar_map_findRow(temp_s1, sp), f32 *, 0x40);
}
