#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the sorted vertex position streams of a node of type 86 (probably a mesh) for a name; the name has to
 * exist; no caller. */
s32 I3dNode_type86_findPointStream(void *arg0, const char *arg1) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8) + 0x40;
    return M2C_FIELD(temp_s0, s32 *, 8) + (I3dNode_findByName(temp_s0, arg1) * 0x10);
}
