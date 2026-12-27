/* Not in window.cpp: the code is the same there, but its last constant would end the constants of the file with a gap, which
 * the check does not accept. */
#include "game/screen/window.h"

extern "C" f32 game_pictureRate;              /* frames per second */

/*
 * Motions are made for 60 frames per second. The Japanese version goes on by the time that a frame of the game takes, the
 * later ones by 1 in every frame.
 */
extern "C" f32 LayoutPlayer_advance(LayoutPlayer *self)
{
#ifdef VERSION_SCPS_15096
    switch (self->mode) {
    case LAYOUT_PLAY_ONCE:
        if (self->frame >= self->lastFrame) {
            self->frame = self->lastFrame;
            self->hasEnded = true;
        } else {
            self->frame += 59.94f / game_pictureRate;
        }
        break;
    case LAYOUT_PLAY_LOOP:
        if (self->frame >= self->lastFrame)
            self->frame -= self->lastFrame;
        else
            self->frame += 59.94f / game_pictureRate;
        break;
    }
#else
    switch (self->mode) {
    case LAYOUT_PLAY_ONCE:
        self->frame += 1.0f;
        if (self->frame >= self->lastFrame) {
            self->frame = self->lastFrame;
            self->hasEnded = true;
        }
        break;
    case LAYOUT_PLAY_LOOP:
        self->frame += 1.0f;
        if (self->frame >= self->lastFrame)
            self->frame -= self->lastFrame;
        break;
    }
#endif
    return self->frame;
}
