#include "common.h"
#include "m2c_macros.h"

s32 strcmp(s8 *, M2C_UNK *);                        /* extern */
extern M2C_UNK D_006CDAA0;

s32 func_00165150(s8 *name) {
    s32 i;
    s32 result = -1;
    for (i = 0; i < 6; i++) {
        if (strcmp(name, func_00165064(i)) == 0) {
            result = i;
            break;
        }
    }
    if (result == -1 && strcmp(name, &D_006CDAA0) == 0)
        result = 4;
    return result;
}
