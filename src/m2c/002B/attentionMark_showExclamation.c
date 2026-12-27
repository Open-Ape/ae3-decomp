#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MGSBikkuriManEntity_addMark();
extern s32 D_006931C8;
extern M2C_UNK D_006F94D8;

/* Shows an exclamation mark at the given place in Mesal Gear Solid; a mark that already has the given name is replaced. */
void attentionMark_showExclamation(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    if (D_006931C8 == 0) {
        Octaword_fromText(sp, &D_006F94D8);
        MGSBikkuriManEntity_create(sp);
    }
    MGSBikkuriManEntity_addMark(D_006931C8, 0, arg0, arg1);
}
