/* Sets the number of the camera that is on in a frame. */
#include "common.h"

/* The class cameraKeeper, see camera_keeper.cpp. */
typedef struct {
    u8 pad00[0x48];
    s8 *switchData;
} CameraKeeper;

void cameraKeeper_setFrameTrack(CameraKeeper *self, int frame, int camera)
{
    self->switchData[frame] = camera;
}
