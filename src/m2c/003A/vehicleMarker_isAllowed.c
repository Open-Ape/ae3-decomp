#include "common.h"

extern s32 D_0069A074;

/* Whether the marker over free vehicles may be shown at the moment. */
s32 vehicleMarker_isAllowed(void) {
    return D_0069A074 == 0;
}
