#include "common.h"
#include "m2c_macros.h"

void *Exdbvar_map_findRow();
M2C_UNK Octaword_fromText();
s32 TrapConfig_getTable();

/* Reads a setting that is a name from trap_config.exdb, for example the sound of the roller handle. */
void *TrapConfig_getName(void *arg0, s32 arg1, M2C_UNK *arg2) {
    u8 sp[0x20];
    s32 temp_s0;
    void *temp_v0;

    temp_s0 = TrapConfig_getTable(arg1);
    Octaword_fromText(sp, arg2);
    temp_v0 = Exdbvar_map_findRow(temp_s0, sp);
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    return arg0;
}
