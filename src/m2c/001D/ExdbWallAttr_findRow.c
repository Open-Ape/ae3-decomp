#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Pair128;

s32 NameMap_find(void *, Pair128);




/* Finds the settings of a material by its name, 0 if there is none or the file was missing; probably unused, because
 * materials are asked for by number. */
s32 ExdbWallAttr_findRow(u8 **arg0, Pair128 arg1) {
    if (*arg0 != NULL) {
        return NameMap_find(*arg0 + 0x10, arg1);
    }
    return 0;
}
