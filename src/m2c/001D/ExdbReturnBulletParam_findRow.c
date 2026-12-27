#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Pair128;

s32 NameMap_find(void *, Pair128);




/* Finds the settings of a bullet that can be sent back by the name of the row, 0 if there is none; called when such an
 * object is made. */
s32 ExdbReturnBulletParam_findRow(u8 **arg0, Pair128 arg1) {
    if (*arg0 != NULL) {
        return NameMap_find(*arg0 + 0x10, arg1);
    }
    return 0;
}
