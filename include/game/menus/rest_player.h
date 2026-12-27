#ifndef GAME_MENUS_REST_PLAYER_H
#define GAME_MENUS_REST_PLAYER_H

#include "game/menus/status_display.h"
#include "game/menus/status_energy.h"

/*
 * The way from the game to the displays on the screen of a stage. Two things are here:
 *
 *   StatusValues (status_energy.h)   the numbers that the displays show. When something changes in the state of the player, the
 *                                    game calls a method of it, and that calls the display.
 *   the stage displays               stageDisplays_create makes all of them when a stage begins, StageDisplaysTask_run moves and
 *                                    draws them in every frame, stageDisplays_delete removes them when it ends.
 *
 * Six displays and the pointer are always made with the stage. Eight others have a function X_get here, which makes the display
 * when it is first asked for, and deletes it if its argument is 1. (FirstPersonHelp has such a function too, in another file.)
 */

extern "C" {
/* ---- The numbers. The object itself is hardly used: most methods go to a display directly. ---------------------------------- */

void statusValues_create();
void statusValues_delete();
StatusValues *statusValues_get();
/* Takes over the state of the player. Only the numbers: the displays that show another one see the change by themselves. */
void StatusValues_readPlayer(StatusValues *self);

void StatusValues_setChips(StatusValues *self, s32 chips);
void StatusValues_addChips(StatusValues *self, s32 chips);
void StatusValues_setRestPlayer(StatusValues *self, s32 lives);         /* adds: 1 or -1. The name is original */
void StatusValues_setMonkeys(StatusValues *self, s32 left);
void StatusValues_setEnergy(StatusValues *self, f32 energy);            /* 0 to 100 */
void StatusValues_setFormTime(StatusValues *self, f32 seconds);
void StatusValues_setFormTimeLeft(StatusValues *self, f32 seconds);
void StatusValues_setFormEnergy(StatusValues *self, u8 atOnce, f32 energy);     /* 100 for each stock */
void StatusValues_setSlingPower(StatusValues *self, f32 power, f32 unused);     /* 0 to 1 */
void StatusValues_onSlingShot(StatusValues *self, s32 shell);
void StatusValues_setRadar(StatusValues *self, s32 target, f32 opacity, f32 unused);    /* RadarTarget */
void StatusValues_setRadarPicture(StatusValues *self, s32 mode);        /* RadarPictureMode */

/* ---- The displays ------------------------------------------------------------------------------------------------------- */

void stageDisplays_create();
void stageDisplays_delete();
struct StageDisplaysTask *stageDisplays_getTask();

SlingSight *SlingSight_get(s32 remove);
RadarDisplay *RadarDisplay_get(s32 remove);
RadarPicture *RadarPicture_get(s32 remove);
SwimGauge *SwimGauge_get(s32 remove);
RobotDisplay *RobotDisplay_get(s32 remove);
CaughtNames *CaughtNames_get(s32 remove);
CookieCrumbs *CookieCrumbs_get(s32 remove);
FreePlaySign *FreePlaySign_get(s32 remove);

/* ---- Marks for the films ------------------------------------------------------------------------------------------------ */

/* The data of a stage has marks with a type of up to 15 letters; ConteLauncher, which starts a film, asks for "player_peep" and
 * for those of its films. An empty byte in the type fits everything, so a type also finds longer ones. */
s32 filmLauncher_countMarks(const u128 *type);
s32 filmLauncher_collectMarks(const u128 *type, struct StageMark **marks);      /* returns how many */
}

/* What a stage calls in each frame. area_addProcesses puts it into the list of tasks of the stage. */
struct StageDisplaysTask {
    const void **vtable;
};

/* A mark, as far as it is used here. */
struct StageMark {
    u128 type;                      /* 0x00 */
    u8 pad10[0x50 - 0x10];
    s32 isUnused;                   /* 0x50: not 0: it is passed over (probably switched off) */
};

/* Gets all marks of the stage, one after the other, from PlaceholderTable_visit. */
struct MarkVisitor {
    const void **vtable;            /* visit, destructor, delete, take */
    u8 pad04[0x10 - 0x04];
};

struct MarkCounter : MarkVisitor {
    u128 type;                      /* 0x10 */
    s32 count;                      /* 0x20 */
};

struct MarkCollector : MarkVisitor {
    u128 type;                      /* 0x10 */
    StageMark **marks;              /* 0x20 */
    s32 count;                      /* 0x24 */
};

#endif
