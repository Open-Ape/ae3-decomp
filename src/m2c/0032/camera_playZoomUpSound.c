#include "common.h"

typedef struct {
    s32 a[8];
} S __attribute__((aligned(16)));

extern S D_00709590;
s32 sound_play(S *);

/* Plays the zoom sound when entering scope or radar view or requesting that the player camera recenter. */
void camera_playZoomUpSound(void) {
    S s = D_00709590;
    sound_play(&s);
}
