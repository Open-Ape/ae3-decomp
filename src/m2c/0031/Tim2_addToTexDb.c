#include "common.h"
#include "m2c_macros.h"

s32 getTexDb();
s32 TexDb_add();
s32 (***playerCamera_findInterface())(M2C_UNK);
s32 snprintf(void *, s32, void *, ...);
extern M2C_UNK D_007091E0;

/* Enters the picture into the texture database, under a name made from its address if none is given, and keeps its
 * number. */
void Tim2_addToTexDb(void *arg0, void *arg1) {
    u8 sp[0x20];
    void *var_s0;

    var_s0 = arg1;
    if (var_s0 == NULL) {
        snprintf(sp, 0x20, &D_007091E0, M2C_FIELD(arg0, s32 *, 0));
        var_s0 = sp;
    }
    M2C_FIELD(arg0, s32 *, 4) = TexDb_add(getTexDb(), var_s0, M2C_FIELD(arg0, s32 *, 0), 0);
}
