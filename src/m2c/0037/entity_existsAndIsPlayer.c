#include "common.h"

/* Whether there is an object and it is the player; stage objects ask this about whoever touches or hits them. */
s32 entity_existsAndIsPlayer(s32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != 0) {
        var_v0 = entity_isPlayer(arg0);
    }
    return var_v0;
}
