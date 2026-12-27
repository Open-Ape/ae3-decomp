#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK NameMap_find();

/* Looks up an object that was registered with the sound system under a name; what these objects are stays open. */
void Sound_findObject(s32 arg0, const char *arg1) {
    u8 sp[0x20];
    Octaword_fromText(sp, arg1);
    NameMap_find(arg0 + 8, sp);
}
