#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionPlayer_reset(void *);
M2C_UNK MotionPlayer_clearQueue(void *);
M2C_UNK PlayerBody_playStanding(void *, M2C_UNK);

void PlayerBody_resetMotions(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4);
    MotionPlayer_reset(M2C_FIELD(temp_s0, void **, 8));
    MotionPlayer_reset(M2C_FIELD(temp_s0, void **, 8) + 0x160);
    M2C_FIELD(M2C_FIELD(temp_s0, void **, 8), s8 *, 0x2B0) = 0;
    MotionPlayer_clearQueue(M2C_FIELD(temp_s0, void **, 8));
    PlayerBody_playStanding(arg0, 0);
}
