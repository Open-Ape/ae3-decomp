#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Pair128;

s32 NameMap_find(void *, Pair128);




/* Row with the given name from the named settings of sound and traps, 0 if there is none; called whenever sound or
 * trap code asks for a setting. */
s32 Exdbvar_map_findRow(u8 **arg0, Pair128 arg1) {
    if (*arg0 != NULL) {
        return NameMap_find(*arg0 + 0x10, arg1);
    }
    return 0;
}
