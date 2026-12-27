#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

struct Name {
    s128 a, b;
};

/* Partial layouts inferred from the field accesses. */
struct Motion {
    u8 pad0[0x140];
    s32 blending;
};
struct Model {
    u8 pad0[0x30];
    u8 visible;
    u8 pad31[0xFC - 0x31];
    Motion *motion;
};
struct Layout;
struct Menu {
    u8 pad0[0x20];
    u8 pauseTracks[0x100];
    u8 answerTracks[0x60];
    Model *model;
    Layout *pause;
    Layout *answer;
    s16 state, next;
    s32 cursor, m194, frames;
    f32 pitch, yaw;
};
struct Stick {
    u8 pad0[0x20];
    s128 direction;
    u8 pad30[0x30];
    f32 length;
};

extern "C" {
extern u32 pads_states;
extern Stick stickInputs;
extern f32 game_pictureTime;
extern const Name D_006FBA30;
void mgsPauseMenu_placeModel(Model *, f32, f32);
s32 Animator_advance(Motion *, s8, s32, f32);
void Animator_updateSimulations(Motion *);
s32 mgsPauseMenu_openLines(Layout *, void *);
s32 mgsPauseMenu_closeLines(Layout *, void *);
s32 mgsPauseMenu_openAnswers(Layout *, void *);
void mgsPauseMenu_drawLines(Layout *, void *, s32);
void mgsPauseMenu_drawAnswers(Layout *, void *, s32);
void mgsPauseMenu_resetLines(Layout *, void *);
void mgsPauseMenu_drawFrame(Layout *, void *);
void mgsPauseMenu_resetAnswers(Layout *, void *);
void mgsPauseMenu_chooseLine(Menu *);
void mgsPauseMenu_chooseAnswer(Menu *);
s32 screenFade_isBusy();
void screenFade_fromBlack(f32);
void mgsStage_stopMusic();
void mgsStage_startMusic();
void mgsSaveScreen_open();
s32 mgsSaveScreen_isClosed();
void mgsSaveScreen_close();
void mgsHintScreen_open();
s32 mgsHintScreen_isClosed();
void mgsHintScreen_close();
void mgsPause_close();
void mgsPause_closeMenu();
void stageCommand_breakGame(const Name *);
}

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: read the low lane as a float. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetZ(s128 v)
{
    return GetX((s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0));
}

static inline void WrapAngle(f32 &angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
}

static inline void ShowModel(Menu *self)
{
    self->next = 0;
    self->state++;
    screenFade_fromBlack(0.3f);
    self->pitch = 0.12f;
    self->yaw = -2.35f;
    mgsPauseMenu_placeModel(self->model, self->pitch, self->yaw);
    self->model->visible = 1;
}

/* Runs the pause menu of Mesal Gear Solid in each frame: opening, choice, its other screens and leaving; the stick
 * turns the hero's figure with a button held. */
extern "C" void mgsPauseMenu_update(Menu *self)
{
    Motion *motion = self->model->motion;
    u32 *buttons = &pads_states;
    f32 length = stickInputs.length;
    s128 direction = stickInputs.direction;
    if ((*buttons & 0x2000) && length > 0.1f) {
        f32 x = GetX(direction) * length;
        f32 z = GetZ(direction) * length;
        self->yaw += x * 0.06283185f;
        self->pitch += z * 0.06283185f;
        WrapAngle(self->pitch);
        WrapAngle(self->yaw);
    }
    mgsPauseMenu_placeModel(self->model, self->pitch, self->yaw);
    Animator_advance(motion, 1, 0, game_pictureTime);
    if (motion->blending)
        Animator_updateSimulations(motion);

    if (self->state < 0)
        return;
    switch ((u16)self->state) {
    case 0:
        if (mgsPauseMenu_openLines(self->pause, self->pauseTracks))
            self->state++;
        break;
    case 1:
        mgsPauseMenu_drawLines(self->pause, self->pauseTracks, self->cursor);
        if (!(*buttons & 0x2000))
            mgsPauseMenu_chooseLine(self);
        break;
    case 2:
        if (mgsPauseMenu_closeLines(self->pause, self->pauseTracks)) {
            self->state = self->next;
            mgsPauseMenu_resetLines(self->pause, self->pauseTracks);
        }
        break;
    case 3:
        mgsPauseMenu_drawFrame(self->pause, self->pauseTracks);
        if (!screenFade_isBusy()) {
            self->model->visible = 0;
            mgsStage_stopMusic();
            mgsSaveScreen_open();
            self->frames = 0;
            self->state++;
        }
        break;
    case 4:
        if (mgsSaveScreen_isClosed() && ++self->frames >= 2) {
            ShowModel(self);
            mgsSaveScreen_close();
            mgsStage_startMusic();
        }
        break;
    case 6:
        mgsPauseMenu_drawLines(self->pause, self->pauseTracks, 3);
        if (mgsPauseMenu_openAnswers(self->answer, self->answerTracks))
            self->state++;
        break;
    case 7:
        mgsPauseMenu_drawAnswers(self->answer, self->answerTracks, self->cursor);
        mgsPauseMenu_drawLines(self->pause, self->pauseTracks, 3);
        if (!(*buttons & 0x2000))
            mgsPauseMenu_chooseAnswer(self);
        break;
    case 8:
        mgsPauseMenu_drawLines(self->pause, self->pauseTracks, 3);
        mgsPauseMenu_resetAnswers(self->answer, self->answerTracks);
        self->state = self->next;
        break;
    case 9:
        mgsPauseMenu_drawFrame(self->pause, self->pauseTracks);
        if (!screenFade_isBusy()) {
            self->model->visible = 0;
            mgsHintScreen_open();
            self->frames = 0;
            self->state++;
        }
        break;
    case 10:
        if (mgsHintScreen_isClosed() && ++self->frames >= 2) {
            ShowModel(self);
            mgsHintScreen_close();
        }
        break;
    case 5:
    case 11:
        mgsPauseMenu_drawFrame(self->pause, self->pauseTracks);
        if (!screenFade_isBusy())
            self->state = self->next;
        break;
    case 12:
        mgsPauseMenu_drawFrame(self->pause, self->pauseTracks);
        mgsPause_close();
        mgsPause_closeMenu();
        break;
    case 13:
        mgsPauseMenu_drawFrame(self->pause, self->pauseTracks);
        if (!screenFade_isBusy()) {
            Name name;
            name = D_006FBA30;
            stageCommand_breakGame(&name);
            mgsPause_close();
            mgsPause_closeMenu();
        }
        break;
    }
}
