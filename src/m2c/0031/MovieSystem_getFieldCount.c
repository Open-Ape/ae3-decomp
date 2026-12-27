#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s32))(M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s64 D_00696FD0;

/* Number of fields of the picture shown so far, up to this moment; nothing uses it. */
s64 MovieSystem_getFieldCount(void) {
    return D_00696FD0;
}
