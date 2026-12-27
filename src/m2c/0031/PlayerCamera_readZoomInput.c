#include "common.h"
#include "m2c_macros.h"

void *cameras_getCurrent();
M2C_UNK PlayerCameraBase_zoomByStick(void *);
extern f32 D_00649800;

/* Enables zoom on the selected radar camera once the right stick drops below half travel, then reads zoom input on
 * subsequent frames. */
void PlayerCamera_readZoomInput(void *arg0) {
    void *temp_v0;

    temp_v0 = cameras_getCurrent();
    if (temp_v0 == arg0) {
        if (M2C_FIELD(temp_v0, u8 *, 0x4D8) != 0) {
            PlayerCameraBase_zoomByStick(temp_v0);
            return;
        }
        if (D_00649800 < 0.5f) {
            M2C_FIELD(temp_v0, u8 *, 0x4D8) = 1U;
        }
    }
}
