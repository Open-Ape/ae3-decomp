#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageCommand_killPlayer(M2C_UNK);
M2C_UNK MGSMetalBody_cameraCloseIn(void *, f32);
M2C_UNK MGSMetalBody_shakeRandomly(void *, M2C_UNK, f32);
M2C_UNK mgsMetal_holdPlayer();
M2C_UNK mgsPlayer_setHealth(M2C_UNK);
extern f32 game_pictureTime;

/* Kills the player when the robot has reached the end of its way and moves the camera closer to the robot; after 16
 * seconds his health is set to 10. */
void MGSMetalBody_stateKillPlayer(void *arg0) {
    f32 temp_f1;

    if (M2C_FIELD(arg0, f32 *, 0x23C) == 0.0f) {
        stageCommand_killPlayer(2);
    }
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.3f);
    MGSMetalBody_cameraCloseIn(arg0, M2C_FIELD(arg0, f32 *, 0x23C));
    mgsMetal_holdPlayer();
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x23C) = temp_f1;
    if (temp_f1 > 16.0f) {
        mgsPlayer_setHealth(0xA);
    }
}
