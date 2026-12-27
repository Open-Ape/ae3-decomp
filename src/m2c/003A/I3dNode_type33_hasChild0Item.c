#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether the list below the first child of a node of type 33 has an entry with this name. No caller in the game. */
s32 I3dNode_type33_hasChild0Item(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, void **, 8), arg1) != 0;
}
