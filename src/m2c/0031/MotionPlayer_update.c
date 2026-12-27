#include "common.h"
#include "m2c_macros.h"

s32 MotionPlayer_advance(void *, f32);
s32 MotionPlayer_startNext(void *);
s32 (***playerCamera_findInterface())(M2C_UNK);

/* Moves one layer on by the time of a frame in seconds and passes on to the next queued motion when one is over. */
void MotionPlayer_update(void *arg0, f32 argf0) {
    if ((M2C_FIELD(arg0, u8 *, 0x150) != 0) && (M2C_FIELD(arg0, s32 *, 0x144) >= 0) && ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), s32 *, 0x40) == 0) || (M2C_FIELD(arg0, u8 *, 0x151) != 0)) && (MotionPlayer_advance(arg0, argf0) == 0) && (MotionPlayer_startNext(arg0) == 0)) {
        M2C_FIELD(arg0, u8 *, 0x151) = 0U;
    }
}
