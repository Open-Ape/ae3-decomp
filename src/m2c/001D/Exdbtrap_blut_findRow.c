#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Pair128;

s32 NameMap_find(void *, Pair128);




/* Row with the given name from the timed commands of breakable objects, 0 if there is none; called when the command
 * list of a breakable object or fragment is made. */
s32 Exdbtrap_blut_findRow(u8 **arg0, Pair128 arg1) {
    if (*arg0 != NULL) {
        return NameMap_find(*arg0 + 0x10, arg1);
    }
    return 0;
}
