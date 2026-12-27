#ifndef GAME_MENUS_TITLE_FIELD_H
#define GAME_MENUS_TITLE_FIELD_H

#include "game/menus/parts.h"

struct Title;                       /* include/game/menus/title.h */

/*
 * A scene is what the game shows between two complete changes: the title, a stage, the film mode. The original file
 * game/scene_switch owns the present one and calls its virtual functions:
 *
 *   enter      once, before the first frame
 *   update     every frame; returns the next scene, or 0 to stay
 *   leave      when there is a next scene, before the destructor; returns how the change happens: 0 at once,
 *              1 at once after waiting for the drawing (sceGsSyncPath), 2 in the next frame
 */

/*
 * A part of a scene that takes part in the passes of each frame. The scene has a list of them. In TitleField_update each
 * pass calls one virtual function of all parts, in this order:
 *
 *   beginFrame 0x00, update 0x08, draw 0x0C, a pass that nothing here uses 0x10, step 0x14, endFrame 0x04
 */
struct FramePart {
    const void **vtable;
};

/* How the title ended: what the player chose, and with it the next scene. */
enum TitleResult {
    TITLE_RUNS = 0,
    TITLE_NEW_GAME = 1,             /* the film "scene01", then the choice of the character (CharacterSelectScene_create) */
    TITLE_CONTINUE = 2,             /* the travel station, or the present stage of a survival game */
    TITLE_SURVIVAL = 3,             /* on a demo disc the entry of the menu that quits the demo */
    TITLE_DEMO = 4                  /* nobody pressed a button for a while: a film, "play01" to "play06" or "advertise" */
};

/* Runs the title as a task, "TitleScreen": creates it, waits until it ends and keeps its result. sizeof is 0x250. */
struct TitleScreen : MenuTaskList {
    GridCell chosen;                /* 0x238: the entry of the title menu */
    Title *title;                   /* 0x240 */
    void *openFiles;                /* 0x244: a list for up to 16 open files (probably); the title puts none into it */
    char *inputArchive;             /* 0x248: the open archive "/etc/ime", the keyboard on the screen */
    s32 result;                     /* 0x24C: TitleResult */

    void run(MenuTask *task) asm("TitleScreen_run");
};

/* The scene of the title. sizeof is 0x1C. */
struct TitleField {
    const void **vtable;
    b8 isEntered;                   /* 0x04: enter was called; set by game/scene_switch */
    void *parts;                    /* 0x08: the list of FramePart */
    FramePart begin;                /* 0x0C: comes first in every pass: the models of the scene */
    FramePart screen;               /* 0x10: sprites and simple shapes */
    FramePart end;                  /* 0x14: comes last: shadows and collision */
    TitleScreen *titleScreen;       /* 0x18 */
};

extern "C" {
/* Makes the scene of the title. */
TitleField *titleField_create();
void TitleField_construct(TitleField *self);

/* The time in the present stage: starts when the stage is entered anew, not after a change of the area. */
void stageTime_reset();
/* In hundredths of a second, at most 359999 (59:59.99). */
s32 stageTime_getHundredths();
/* Counts one frame for the time in the stage and for "total_play_time", which is saved with the game. */
void playTime_countFrame();

extern s32 title_demoNumber;
}

#endif
