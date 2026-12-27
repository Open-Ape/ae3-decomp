#include "common.h"

extern s32 D_0069A074;

/* Hides the marker over free vehicles for a number of frames; called after getting out and during the introduction of
 * a stage. */
void vehicleMarker_hideForFrames(s32 arg0) {
    D_0069A074 = arg0;
}
