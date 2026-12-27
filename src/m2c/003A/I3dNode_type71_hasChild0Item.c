#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether one of the entries below the first child of a record of type 71 (purpose open) has this name. */
s32 I3dNode_type71_hasChild0Item(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, void **, 8), arg1) != 0;
}
