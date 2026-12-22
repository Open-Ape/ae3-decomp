#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004DD780();    /* extern */
extern M2C_UNK D_00647A78;

void func_0020B8F0(s32 arg0) {
    void *list = &D_00647A78;
    if (M2C_FIELD(list, s32 **, 4) != M2C_FIELD(list, s32 *, 8)) {
        if (M2C_FIELD(list, s32 **, 4) != NULL) {
            *M2C_FIELD(list, s32 **, 4) = arg0;
        }
        M2C_FIELD(list, s32 **, 4) = (s32 *) (M2C_FIELD(list, s32 **, 4) + 1);
    } else {
        func_004DD780(&D_00647A78, M2C_FIELD(list, s32 **, 4), &arg0);
    }
}
