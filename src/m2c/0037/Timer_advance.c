#include "common.h"

extern f32 game_pictureTime;

void Timer_advance(f32 *arg0, f32 fparg0) {
    *arg0 += game_pictureTime * fparg0;
}
