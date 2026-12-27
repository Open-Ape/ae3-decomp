#include "common.h"
#include "game/movies/PlayerCamera.h"

f32 PlayerCamera_getYawFromTarget(void *, f32);
void *scopeCamera_find();

/* Resets the framing offsets and zoom input when selected, aligning yaw with the target if the previous view was the
 * scope. */
void PlayerCamera_start(PlayerCamera *self, void *arg1) {
    f32 temp_f0;

    if (arg1 != 0) {
        if (arg1 == scopeCamera_find()) {
            f32 zero = 0.0f;
            temp_f0 = PlayerCamera_getYawFromTarget(self, zero);
            self->unknown_230 = temp_f0;
            *(f32 *)&self->unknown_238 = temp_f0;
            *(f32 *)&self->unknown_224 = zero;
            *(f32 *)&self->unknown_234 = temp_f0;
            *(f32 *)&self->unknown_220 = zero;
        }
        self->corrected = 1;
    }
    f32 reset = 0.0f;
    self->unknown_4D8 = 0;
    self->side_value = reset;
    self->side_end = reset;
    self->side_start = reset;
    self->side_duration = reset;
    self->side_time = reset;
    self->forward_value = 4.5f;
    self->forward_end = 4.5f;
    self->forward_duration = reset;
    self->forward_start = 4.5f;
    self->forward_time = reset;
}
