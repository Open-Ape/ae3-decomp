/* The number of the camera that is on in a frame. */
#include "common.h"

/* The class cameraKeeper, see camera_keeper.cpp. */
typedef struct {
    u8 pad00[0x48];
    s8 *switchData;
} CameraKeeper;

int cameraKeeper_getFrameTrack(CameraKeeper *self, int frame)
{
    return self->switchData[frame];
}
