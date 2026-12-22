#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_0063F980;

void func_001EE53C(s32 arg0) {
    void *list = &D_0063F980;
    if (M2C_FIELD(list, s32 **, 4) != M2C_FIELD(list, s32 *, 8)) {
        if (M2C_FIELD(list, s32 **, 4) != NULL) {
            *M2C_FIELD(list, s32 **, 4) = arg0;
        }
        M2C_FIELD(list, s32 **, 4) = (s32 *) (M2C_FIELD(list, s32 **, 4) + 1);
    } else {
        func_004CEDC4(&D_0063F980, M2C_FIELD(list, s32 **, 4), &arg0);
    }
}
