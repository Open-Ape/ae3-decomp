#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Pair128;

s32 NameMap_find(void *, Pair128);




/* Returns the row with a name, or 0 if it does not exist; used for camera points and general numbers of the bosses. */
s32 Exdbboss_float_tbl_findRow(u8 **arg0, Pair128 arg1) {
    if (*arg0 != NULL) {
        return NameMap_find(*arg0 + 0x10, arg1);
    }
    return 0;
}
