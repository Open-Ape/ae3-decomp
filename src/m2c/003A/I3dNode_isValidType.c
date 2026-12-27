#include "common.h"

/* Tells whether a model file may contain a record of this type. */
s32 I3dNode_isValidType(s32 arg0) {
    s32 var_v0;

    if ((arg0 == 4) || (arg0 == 0x16) || (arg0 == 0x24) || (arg0 == 0x2C) || (arg0 == 0x2E) || (arg0 == 0x2F) || (arg0 == 0x36) || (arg0 == 0x3F) || (arg0 == 0x40) || (arg0 == 0x41) || (arg0 == 0x48) || (arg0 == 0x4E) || (var_v0 = 1, (arg0 == 0x51))) {
        var_v0 = 0;
    }
    return var_v0;
}
