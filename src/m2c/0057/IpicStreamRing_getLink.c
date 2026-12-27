#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* Tells the ring where a stream keeps the pointers to its neighbours. */
s32 IpicStreamRing_getLink(s32 arg0, s32 arg1) {
    return arg1;
}
