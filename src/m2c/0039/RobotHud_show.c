#include "common.h"
#include "m2c_macros.h"

void RobotDisplay_showAim(void *, f32, f32);
void RobotDisplay_showBoost(void *, f32);
void RobotDisplay_showOverheat(void *);
void *RobotDisplay_get(s32);
M2C_UNK RobotDisplay_showWarning(void *);
M2C_UNK RobotHud_showTarget(void **);

/* Shows the display for this frame while the player drives: sight, target, boost gauge, overheating and the warning of
 * low health. */
void RobotHud_show(void **arg0) {
    void *temp_a0;
    void *temp_t7;
    void *temp_v0;

    temp_v0 = RobotDisplay_get(0);
    temp_a0 = temp_v0;
    if (M2C_FIELD(*arg0, u8 *, 0x990) != 0) {
        RobotDisplay_showOverheat(temp_a0);
    }
    RobotDisplay_showAim(temp_v0, 0.0f, -0.2f);
    RobotHud_showTarget(arg0);
    RobotDisplay_showBoost(temp_v0, M2C_FIELD(*arg0, f32 *, 0x988) * 0.5f);
    temp_t7 = *arg0;
    if ((M2C_FIELD(temp_t7, f32 *, 0x60) / M2C_FIELD(temp_t7, f32 *, 0x64)) < 0.3f) {
        RobotDisplay_showWarning(temp_v0);
    }
}
