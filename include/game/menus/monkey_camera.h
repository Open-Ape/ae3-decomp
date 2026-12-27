#ifndef GAME_MENUS_MONKEY_CAMERA_H
#define GAME_MENUS_MONKEY_CAMERA_H

/*
 * The monkey camera: what stands around the picture of a monkey while the camera of the stage introduces it. It shows its
 * name, a note, its birthday, the color of its pants and five marks for each of its properties. C++ only.
 *
 * It is made when a stage begins and freed when it ends. StageMonkeyCamera_update, a step of a scripted scene, opens it with the name of
 * a monkey and closes it at the events "closeMonkeyCamera", "beginModelEvent", "killPlayer" and "beginGetyou". While it is
 * open, the energy display and the gadget buttons are faded out, and that step waits and counts the frames for the play time.
 *
 * MonkeyCameraTask_run runs one of three steps in each frame: monkeyCamera_stepStart, monkeyCamera_stepOpening, in which
 * everything comes in, and monkeyCamera_stepShown until it is closed.
 *
 * Each part is a layout of its own with its values. Lengths of the screen are parts of its width and height, times are frames.
 */

#include "game/menus/parts.h"

/* The sign that the camera is running, layout "sc_live". */
struct MonkeyCameraLive {
    UiLayout *layout;
    f32 end, time;                  /* 0x04: of its animation, which begins again at the end */
};

/* The help for the buttons, layout "sc_help". sizeof is 0x20. */
struct MonkeyCameraHelp {
    UiLayout *layout;
    s32 l1Part, l2Part;             /* 0x04: "but_l1", "but_l2" */
    f32 l1Opacity;                  /* 0x0C: 0.5, half transparent */
    f32 l2Scale;                    /* 0x10: 1.5 about every 48 frames, then it shrinks to 1 */
    f32 l2ScaleSpeed;               /* 0x14 */
    s32 frames;                     /* 0x18: since it began to shrink */
    f32 unknown_1C;                 /* 0.092, set when the camera opens and not used */
};

/* The figure of the monkey with its pants, layouts "sc_stat" and "sc_stat_saru". sizeof is 0x2C. */
struct MonkeyCameraFigure {
    UiLayout *layout;
    s32 pantsPart, monkeyPart, charmedPart; /* 0x04: "pants", "saru", "sayaka" */
    bool isCharmed;                 /* 0x10: MonkeyInfo::isCharmed: shows the last part */
    s32 pantsPicture;               /* 0x14 */
    f32 time, end;                  /* 0x18: of its animation */
    UiLayout *monkeyLayout;         /* 0x20 */
    f32 monkeyTime, monkeyEnd;      /* 0x24 */
};

/* The plates behind the marks and the picture of the attack, layout "sc_base". sizeof is 0x14. */
struct MonkeyCameraPlates {
    enum { LEFT_PARTS = 4 };

    UiLayout *layout;
    s8 leftParts[LEFT_PARTS];       /* 0x04: they come from the left, the others from the right */
    f32 slide;                      /* 0x08: 0 outside, 1 in its place; it goes a little beyond and comes back */
    f32 speed;                      /* 0x0C: for each frame */
    bool isSettling;                /* 0x10: it was beyond its place */
};

/* The marks, layout "sc_star". sizeof is 0x98. */
struct MonkeyCameraMarks {
    enum Row { ALERT = 0, SPEED = 1, AGGRESSION = 2, TEMPER = 3, ROWS = 4 };
    enum { COLUMNS = 5 };

    UiLayout *layout;
    s32 parts[ROWS][COLUMNS];       /* 0x04: "s_keikai_%d", "s_subayasa_%d", "s_kougeki_%d", "s_tanki_%d" */
    f32 slide[COLUMNS];             /* 0x54: as in MonkeyCameraPlates, for each column */
    f32 speed[COLUMNS];             /* 0x68 */
    bool isSettling[COLUMNS];       /* 0x7C */
    s32 delay[COLUMNS];             /* 0x84: frames until the column begins to move: 4 to 8 */
};

/* The entry in the list of what the game does in each frame of a stage. */
struct MonkeyCameraTask {
    const void **vtable;
};

/* A row of the table "monkeyprofile.exdb". */
struct MonkeyProfile {
    u8 pad000[0x3B8];
    s32 number;                     /* 0x3B8: as in MonkeyInfo */
};

extern "C" {
extern UiStep monkeyCamera_step;
extern simd::Octaword monkeyCamera_monkeyName;
extern s32 monkeyCamera_nameText, monkeyCamera_noteText, monkeyCamera_birthdayText;
extern MonkeyCameraLive *monkeyCamera_live;
extern MonkeyCameraHelp *monkeyCamera_help;
extern MonkeyCameraFigure *monkeyCamera_figure;
extern MonkeyCameraPlates *monkeyCamera_plates;
extern MonkeyCameraMarks *monkeyCamera_marks;
extern f32 monkeyCamera_opacity;            /* of everything: 0 to 1 */
extern const s32 monkeyCamera_pantsColors[8];     /* the color of the pants (MonkeyInfo::pants) for each picture */

MonkeyProfile *monkeyCamera_findProfile(const simd::Octaword *monkey);
void monkeyCamera_create();
void monkeyCamera_delete();
void monkeyCamera_open(const simd::Octaword *monkey);
void monkeyCamera_close();
bool monkeyCamera_isOpen();
void monkeyCamera_stepStart();
void monkeyCamera_stepOpening();
void monkeyCamera_stepShown();
MonkeyCameraTask *monkeyCamera_getTask();

void MonkeyCameraHelp_animate(MonkeyCameraHelp *self);

void MonkeyCameraFigure_construct(MonkeyCameraFigure *self);
void MonkeyCameraFigure_destruct(MonkeyCameraFigure *self);
void MonkeyCameraFigure_setPants(MonkeyCameraFigure *self, s32 color);
void MonkeyCameraFigure_advance(MonkeyCameraFigure *self);

void MonkeyCameraPlates_draw(MonkeyCameraPlates *self);

void MonkeyCameraMarks_construct(MonkeyCameraMarks *self);
void MonkeyCameraMarks_setRow(MonkeyCameraMarks *self, s32 row, s32 marks);
void MonkeyCameraMarks_draw(MonkeyCameraMarks *self);

void MonkeyCameraTask_run(MonkeyCameraTask *self);
void MonkeyCameraTask_doNothing(MonkeyCameraTask *self);
void MonkeyCameraTask_destruct(MonkeyCameraTask *self);
void MonkeyCameraTask_delete(MonkeyCameraTask *self);
}

#endif
