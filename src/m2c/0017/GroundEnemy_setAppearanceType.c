#include "common.h"
#include "m2c_macros.h"

s32 textList_findPrefix(s8 **, s8 *);
extern M2C_UNK D_006A6670;

/* Converts the appearance option text into the stored entrance type, using -1 if no entry matches. */
void GroundEnemy_setAppearanceType(void *arg0, s8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x64) = textList_findPrefix(&D_006A6670, arg1);
}
