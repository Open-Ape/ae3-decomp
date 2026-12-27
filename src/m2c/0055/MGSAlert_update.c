#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct {
    s32 state, request;
    f32 timer;
} State;

s32 pauseMenu_isOpen(void);
void MGSDispUI_showEnemySpeak(s32);
s32 sound_play(const Name *);
void MGSAlert_chooseMusic(void *, s32);
extern f32 game_pictureTime;
extern Name D_00701200, D_00701220;

/* Runs the alarm: a report starts it, 10 seconds without one lead to 20 seconds of search, then all is calm again;
 * pause menu time does not count. */
void MGSAlert_update(State *self)
{
    Name sound;
    if (self->state == 0) {
        MGSAlert_chooseMusic(self, 0);
        if (self->request != 0) {
            sound = D_00701200;
            sound_play(&sound);
            self->state = 1;
            self->timer = 1.0f;
            MGSAlert_update(self);
        }
    } else if (self->state == 1) {
        MGSAlert_chooseMusic(self, 1);
        if (self->request == 2) {
            self->state = 2;
            self->timer = 10.0f;
            MGSAlert_update(self);
        } else if (self->request == 1) {
            self->timer = 1.0f;
        } else if (!pauseMenu_isOpen()) {
            self->timer -= game_pictureTime;
            if (self->timer <= 0.0f) {
                self->timer = 0.0f;
                self->state = 0;
                MGSAlert_update(self);
            }
        }
    } else if (self->state == 2) {
        MGSAlert_chooseMusic(self, 2);
        if (self->request != 0) {
            self->timer = 10.0f;
        } else if (!pauseMenu_isOpen()) {
            self->timer -= game_pictureTime;
            if (self->timer <= 0.0f) {
                self->state = 3;
                self->timer = 20.0f;
                MGSAlert_update(self);
            }
        }
    } else if (self->state == 3) {
        if (self->request != 0) {
            self->state = 2;
            self->timer = 10.0f;
            MGSAlert_update(self);
        } else if (!pauseMenu_isOpen()) {
            self->timer -= game_pictureTime;
            if (self->timer <= 0.0f) {
                self->timer = 0.0f;
                self->state = 0;
                MGSAlert_update(self);
                sound = D_00701220;
                sound_play(&sound);
                MGSDispUI_showEnemySpeak(3);
            }
        }
    }
}
