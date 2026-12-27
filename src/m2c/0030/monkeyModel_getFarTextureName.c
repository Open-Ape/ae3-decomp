#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 getTexDb();
s32 TexDb_findText();
void *Octaword_fromText();
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);
extern M2C_UNK D_00706148;

/* Gives the name of the texture that a monkey wears when it is far away, or an empty name if it has none of its own. */
s128 *monkeyModel_getFarTextureName(s128 *arg0, s32 arg1) {
    u8 sp[0x20];
    s128 temp_t7;

    sprintf(sp, &D_00706148, arg1);
    if (TexDb_findText(getTexDb(), sp) >= 0) {
        Octaword_fromText(arg0, sp);
    } else {
        temp_t7 = 0;
        M2C_FIELD(arg0, s128 *, 0) = temp_t7;
        M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    }
    return arg0;
}
