#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether one of the entries below the second child of a record of type 71 (purpose open) has this name. */
s32 I3dNode_type71_hasChild1Item(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x10, arg1) != 0;
}
