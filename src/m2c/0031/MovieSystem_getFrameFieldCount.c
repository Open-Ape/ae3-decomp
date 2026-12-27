#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s32))(M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s64 D_00696FD8;

/* Number of fields of the picture shown until the start of this frame; it stays the same for the whole frame. */
s64 MovieSystem_getFrameFieldCount(void) {
    return D_00696FD8;
}
