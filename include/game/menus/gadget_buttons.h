#ifndef GAME_MENUS_GADGET_BUTTONS_H
#define GAME_MENUS_GADGET_BUTTONS_H

/*
 * The gadgets on the four buttons, as the player sees them in a stage, and the screen of the warp gate in the travel station.
 * The same original file has NamedLayout (named_layout.h) and TextMessage (include/text_message.h).
 */
#include "game/menus/named_layout.h"
#include "game/menus/player_status.h"

struct ScreenPlace;

/* One coordinate of a place, 0 x or 1 y, that is read out of the 128 bits. */
struct Coordinate {
    /* matching device: the const member decides the order in which GadgetButtons_draw stores the two members. */
    ScreenPlace *const place;
    s32 axis;

    Coordinate(ScreenPlace *place, s32 axis) : place(place), axis(axis) {}
    operator f32() const;
};

/* A place on the screen: parts of its width and height, and 0 and 1. Layout_getPicturePoint returns it as one number of 128 bits. */
struct ScreenPlace {
    f32 x, y, z, w;

    ScreenPlace() {}
    void operator=(u128 place) { *(u128 *)this = place; }
    Coordinate operator[](s32 axis) { return Coordinate(this, axis); }
};

/* ---- The four buttons ------------------------------------------------------------------------------------------------ */

/* The reel: the row of all gadgets that goes past one button, for the quick change. */
enum ReelState {
    REEL_CLOSED = 0,
    REEL_OPENS = 1,
    REEL_OPEN = 2,
    REEL_CLOSES = 3
};

enum {
    REEL_PICTURES = 6,              /* five places and the one that comes in */
    PICTURE_MISSING = 11            /* the picture for a gadget that the player does not have */
};

/*
 * The display of the four buttons in a corner of the screen, each with its gadget. The one in use is larger. A sign beside
 * the club or the net says that the player has lost it: a monkey has it, or it lies in some area (probably).
 *
 * Pressing the button of the selected gadget again opens the reel (openReel). Each further press turns it to the next gadget that
 * the player has (turnReel), and the code of the player puts that gadget on the button (NormalCostume_chooseGadget). Another button closes the
 * reel. If the new gadget was on another button already, closeReel gives all buttons their old gadgets back, and that other
 * button is the selected one.
 *
 * stageDisplays_create makes the display when a stage begins; gadgetButtons_instance points to it. update and draw run in every frame
 * (StageDisplaysTask_run). Its layout is "rgcs", its layer of sprites 9. sizeof is 0x200.
 */
struct GadgetButtons {
    UiLayout *layout;
    /* numbers of parts of the layout, for each button: "base_ci", "f_ci", "gm_ci", "sa_ci" and the same with cr, sq, tr */
    s8 bases[BUTTONS];              /* 0x04: the button */
    s8 frames[BUTTONS];             /* 0x08: around the selected one */
    s8 pictures[BUTTONS];           /* 0x0C: the gadget */
    s8 signs[BUTTONS];              /* 0x10: the gadget is lost */
    s8 selected;                    /* 0x14: PlayerStatus::selected in the last frame */
    f32 sizes[BUTTONS];             /* 0x18: of the buttons; goes back to 1 */
    f32 sizeSpeeds[BUTTONS];        /* 0x28: per frame */
    u8 pad38[0x40 - 0x38];
    ScreenPlace basePlaces[BUTTONS];     /* 0x40: only written */
    f32 opacity;                    /* 0x80 */
    f32 opacityTarget;              /* 0x84 */
    f32 opacitySpeed;               /* 0x88: per frame */
    bool isFading;                  /* 0x8C */
    f32 frameAngle;                 /* 0x90: radians; the frame grows and shrinks with its sine */
    f32 frameSize;                  /* 0x94: is added to the size of the frame */
    u8 pad98[0xA0 - 0x98];
    ScreenPlace framePlaces[BUTTONS];    /* 0xA0 */
    ScreenPlace picturePlaces[BUTTONS];  /* 0xE0 */
    f32 pulse;                      /* 0x120: is added to the size of the selected gadget */
    s32 pulseFrames;                /* 0x124: the first four frames after a selection keep it */
    f32 anglesX[BUTTONS];           /* 0x128: radians: the gadgets float a little to the left and right, */
    f32 anglesY[BUTTONS];           /* 0x138: and up and down */

    s32 reel;                       /* 0x148: ReelState */
    f32 offsetsX[BUTTONS];          /* 0x14C: how far the buttons are moved to make room for the reel */
    f32 offsetsY[BUTTONS];          /* 0x15C */
    f32 reelOpenness;               /* 0x16C: 0 closed to 1 open; the other buttons are then smaller and paler */
    f32 reelTurn;                   /* 0x170: from one gadget (0) to the next (1) */
    s32 reelSteps;                  /* 0x174: how many more gadgets it passes before it stops */
    s32 reelButton;                 /* 0x178: the button that has the reel */
    s32 reelGadget;                 /* 0x17C: the gadget in the middle */
    s32 buttonsBefore[BUTTONS];     /* 0x180: PlayerItems::buttons when the reel was opened */
    bool isTurning;                 /* 0x190 */
    s32 gadgets[11];                /* 0x194: PlayerItems::gadgets by number when the reel was opened; place 0 is not filled */
    f32 reelSize;                   /* 0x1C0: of the gadget in the middle; goes back to 1 */
    f32 reelSizeSpeed;              /* 0x1C4 */
    UiSprite *reelPictures[REEL_PICTURES];  /* 0x1C8 */
    UiSprite *reelNumbers[REEL_PICTURES];   /* 0x1E0: the number of a gadget that the player does not have yet */
    f32 glow;                       /* 0x1F8: the gadget in the middle lights up, 1 to 0 */
    s32 costume;                    /* 0x1FC: PlayerItems::costume in the last frame */

    GadgetButtons();
};

/* ---- The warp gate --------------------------------------------------------------------------------------------------- */

enum { STAGES = 28 };

/* The numbers of some stages, in the order of the story. */
enum StageNumber {
    STAGE_BOSS1 = 3,
    STAGE_BOSS2 = 8,
    STAGE_BOSS3 = 12,
    STAGE_BOSS4 = 17,
    STAGE_BOSS5 = 21,
    STAGE_TOMO = 23,
    STAGE_BOSS6 = 24,
    STAGE_SPACE = 25,
    STAGE_SPECTER1 = 26,
    STAGE_SPECTER2 = 27
};

struct StageNames {
    simd::Octaword name;
    simd::Octaword progress;        /* the value of "stage_progress" while this stage is the next one; only the last stage has
                                       another one than its name, "round2": the story is over */
};

/* How a stage is started: the second argument of stageCommand_enterNorma ("enterNorma"). */
enum StageMode {
    STAGE_NORMAL = 0,
    STAGE_TIME_ATTACK = 3,
    STAGE_FREE_PLAY = 4
};

/*
 * The parts of the screen, each with a layout of its own in the layer of sprites 15. The functions in the original file
 * tables/table_base make and free them. "slides" are the distances from which their parts come in when another stage is chosen.
 */

/* The mark that the stage is done: layout ss_clearmark. */
struct StageClearMark {
    UiLayout *layout;
    f32 lastFrame, frame;           /* 0x04: of the animation */
    f32 slides[3];                  /* 0x0C */
};

/* The three parts of a stage in the row. */
enum {
    ROW_BASE = 0,                   /* s_base01, ...: the state of the stage */
    ROW_PICTURE = 1,                /* s_stage01, ... */
    ROW_LIGHT = 2                   /* s_stageFx04, ...: light over the chosen one */
};

/* StageRow without its first two members. */
struct StageRowState {
    f32 scroll, scrollTarget;       /* 0x00: the row is moved to the left by so much */
    s16 parts[3][STAGES];           /* 0x08: numbers of the parts of the layout: ROW_BASE, ... */
    f32 frames[STAGES];             /* 0xB0: of the animation */
    f32 sizes[STAGES];              /* 0x120 */
    s32 chosen;                     /* 0x190: warpGate_stage in the last frame */

    f32 size(s32 i) { return sizes[i]; }
    void shrink(s32 i, f32 step, f32 smallest)
    {
        sizes[i] -= step;
        if (sizes[i] <= smallest)
            sizes[i] = smallest;
    }
    void nextFrame(s32 i, f32 last)
    {
        if (frames[i] >= last)
            frames[i] = frames[i] - last;
        else
            frames[i] = frames[i] + 1.0f;
    }
};

/* The row of the pictures of all stages: layout ss_wayicon. */
struct StageRow {
    UiLayout *layout;
    f32 lastFrame;                  /* 0x04 */
    f32 scroll, scrollTarget;       /* 0x08: as in StageRowState */
    s16 parts[3][STAGES];           /* 0x10 */
    f32 frames[STAGES];             /* 0xB8 */
    f32 sizes[STAGES];              /* 0x128 */
    s32 chosen;                     /* 0x198 */

    /* matching device: the same members seen from a second address, as StageRow_draw needs it. */
    StageRowState *row() { return (StageRowState *)&scroll; }
};

/* How many monkeys are caught, and how many there are: layout ss_saru. sizeof is 0x4C. */
struct MonkeyCount {
    UiLayout *layout;
    f32 lastFrame, frame;           /* 0x04 */
    f32 slides[6];                  /* 0x0C: of the six parts from monkey to all1 */
    s32 monkey;                     /* 0x24: part jnt_Saru|saru: the head of a monkey */
    s32 caught10, caught1;          /* 0x28: num_f_1, num_f_2: the digits */
    s32 slash;                      /* 0x30 */
    s32 all10, all1;                /* 0x34: num_r_1, num_r_2 */
    s32 caught100, all100;          /* 0x3C: num_f_0, num_r_0: never shown */
    s32 specter;                    /* 0x44: a head of Specter instead of the monkey */
    bool isSpecter;                 /* 0x48: a stage with one opponent */
};

/* The name of the stage, one picture for each: layout ss_stage_name. */
struct StageTitle {
    UiLayout *layout;
    f32 closed;                     /* 0x04: 1 to 0: it unfolds */
};

/* The best time in the time attack: layout ss_time. sizeof is 0x60. */
struct BestTime {
    UiLayout *layout;
    f32 unknown_04;                 /* 1 */
    s32 best;                       /* 0x08: the word */
    s32 tenths;                     /* 0x0C: cupnum4 */
    s32 dash2;                      /* 0x10 */
    s32 seconds1, seconds10;        /* 0x14: cupnum3, cupnum2 */
    s32 dash1;                      /* 0x1C */
    s32 minutes1, minutes10;        /* 0x20: cupnum1, cupnum0 */
    s32 cup;                        /* 0x28: cupicon: gold, silver or bronze */
    s32 cross;                      /* 0x2C: batsu: never shown */
    f32 slides[10];                 /* 0x30: of the ten parts */
    s32 frames;                     /* 0x58: since the stage was chosen; stops at SHOWN */
    f32 opacity;                    /* 0x5C */

    enum { SHOWN = 210 };           /* then it makes room for StageModeHelp */
};

/* Which buttons start the stage in another way: layout ss_help. sizeof is 0x30. */
struct StageModeHelp {
    UiLayout *layout;
    s32 unknown_04;
    s32 freePlayNg, timeAttackNg;   /* 0x08: "not possible": never shown */
    s32 timeAttackBase, timeAttackName, start;  /* 0x10: START for the time attack */
    s32 freePlayBase, freePlayName, select;     /* 0x1C: SELECT for free play */
    f32 height;                     /* 0x28: goes to 1 if free play is possible too; below that all is moved down */
    f32 flash;                      /* 0x2C: size and brightness: 2 to 1 */
};

/* The arrows at both sides: layout ss_arrow. */
struct StageArrows {
    UiLayout *layout;
    s32 unknown_04;
    f32 lastFrame, frame;           /* 0x08 */
    s32 left[2], right[2];          /* 0x10: arrowL1, arrowL2, arrowR1, arrowR2 */
};

struct WarpGateCamera;
struct WarpGatePreview;             /* two pictures of the chosen stage, in tables/table_base */

/*
 * The screen itself. warpGateLauncher_create has it made for the warp gate in the travel station (ScreenLauncherEntity). Its functions are
 * in tables/table_base: they open the files, run warpGate_step in each frame and close it when warpGate_isFinished is set.
 * It is a ModalScreen (memory_card.h). sizeof is 0x60.
 */
struct WarpGateScreen {
    const void **vtable;
    u8 wasActive, isActive;         /* 0x04: true or false, as isOpen */
    void *files;                    /* 0x08: the folder /etc/warpgate (probably) */
    WarpGateCamera *camera;         /* 0x0C */
    bool hasCamera;                 /* 0x10: the camera of the screen is the one in use */
    u8 pad11[0x20 - 0x11];
    simd::Octaword cameraName;      /* 0x20 */
    u8 isOpen;                      /* 0x40 */
    s32 stageFiles;                 /* 0x44: handle of str/stages.bin */
    s32 current, pending, previous; /* 0x48: the stage in the preview, the one that is being read, the one to free */
    s32 unknown_54;
};

/* What findNewEquipment finds for a stage: the gadget or the costume that the player gets before it, or 0 for both. */
struct NewItem {
    s32 gadget, costume;
    simd::Octaword tutorial;        /* the stage in which its use is taught */
};

extern "C" {
extern GadgetButtons *gadgetButtons_instance;
extern PlayerStatus playerStatus;

void GadgetButtons_construct(GadgetButtons *self);
void GadgetButtons_destruct(GadgetButtons *self);
void GadgetButtons_readCostume(GadgetButtons *self);
void GadgetButtons_update(GadgetButtons *self);
void GadgetButtons_draw(GadgetButtons *self);
s32 GadgetButtons_getReelState(GadgetButtons *self);
void GadgetButtons_openReel(GadgetButtons *self);
s32 GadgetButtons_turnReel(GadgetButtons *self);
void GadgetButtons_closeReel(GadgetButtons *self, s32 unused);
s32 GadgetButtons_findNextGadget(GadgetButtons *self);
void GadgetButtons_fadeTo(GadgetButtons *self, f32 opacity, f32 speed);

extern UiStep warpGate_step;
extern s32 warpGate_stage, warpGate_newestStage;
extern StageNames warpGate_stages[STAGES];

WarpGateScreen *warpGate_createScreen();
void warpGate_approach();           /* the first step */
}

#endif
