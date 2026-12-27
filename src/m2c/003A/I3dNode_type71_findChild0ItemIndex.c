#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the entries below the first child of a record of type 71 (purpose open) by name and returns the number, or
 * -1. */
void I3dNode_type71_findChild0ItemIndex(void *arg0, const char *arg1) {
    I3dNode_findByName(M2C_FIELD(arg0, void **, 8), arg1);
}
