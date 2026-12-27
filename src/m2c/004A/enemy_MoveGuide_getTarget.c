#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* The default guide supplies the destination already stored in the movement action. */
s128 enemy_MoveGuide_getTarget(s32 arg0, void *arg1) {
    return M2C_FIELD(arg1, s128 *, 0x20);
}
