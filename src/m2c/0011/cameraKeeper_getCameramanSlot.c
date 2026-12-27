#include "common.h"

/* Slot of the cast that holds the monkey behind the camera with this number: slot 4 for camera 0, after the four actors. */
s32 cameraKeeper_getCameramanSlot(s32 arg0, s32 arg1) {
    return arg1 + 4;
}
