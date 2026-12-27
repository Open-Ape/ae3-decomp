#ifndef GAME_MENUS_PAUSE_H
#define GAME_MENUS_PAUSE_H

/*
 * The pause menu. START opens its first page, SELECT opens the page of the gadgets at once.
 *
 *   first page   a ring of five entries: back to the game, quit, options, quick costume, gadgets
 *   quit         a ring of two or three entries: no, yes, and in one mode of the game "start again"
 *   options      the menu of its own original file; the pause menu only hands it the input
 *   costumes     a ring of seven: which costume the player changes into with the quick button
 *   gadgets      a ring of seven models: the player puts gadgets on the four buttons
 *
 * The menu is made when a stage begins (pauseMenu_create) and freed when it ends. In between, PauseMenuTask_run calls the
 * present step in every frame, also while the menu is closed. A step is a plain function; it goes on by setting the next one.
 * Each page has a step that enters it, one that waits for the player, one that leaves it for the first page and one that
 * closes the whole menu from there.
 *
 * All fades count in opacity for each frame: 0.08 are 13 frames. Places are parts of the screen, as in parts.h.
 */

#include "game/menus/options.h"
#include "game/menus/parts.h"
#include "game/menus/player_status.h"

#ifdef __cplusplus

/* pauseMenu_request: what the player opened the menu with. It stays set until the menu is closed. */
enum PauseRequest {
    PAUSE_CLOSED = 0,
    PAUSE_WITH_START = 1,           /* begins with the first page */
    PAUSE_WITH_SELECT = 2           /* begins with the page of the gadgets */
};

/* The entries of the first page. */
enum PauseEntry {
    PAUSE_CONTINUE = 0,
    PAUSE_QUIT = 1,
    PAUSE_OPTIONS = 2,
    PAUSE_COSTUMES = 3,
    PAUSE_GADGETS = 4,
    PAUSE_CANCEL = 9                /* only as a result of MainRing_readInput: the player goes back */
};

enum QuitEntry {
    QUIT_NO = 0,
    QUIT_YES = 1,
    QUIT_RESTART = 2                /* only if the value game_mode is 3 */
};

enum {
    COSTUMES = 7,
    BLUE_RINGS = 16,
    STATUS_WINDOWS = 18
};

/* The entries of the ring of gadgets. The number of the gadget itself is one more. */
enum PauseGadget {
    PAUSE_CLUB = 0,
    PAUSE_NET = 1,
    PAUSE_RADAR = 2,
    PAUSE_HOOP = 3,
    PAUSE_SLINGSHOT = 4,
    PAUSE_CAR = 5,
    PAUSE_FLYER = 6
};

/* The present step. Its functions are in another file, for three other menus as well (probably):
 *   StepRunner_start(step, function)        constructor with the first function
 *   StepRunner_change(step, function)        goes on with another function
 *   StepRunner_run(step)                  calls the function if there is one
 *   StepRunner_stop(step)                  no function any more */
struct PauseStep {
    void (*run)();
    b8 isStarted;                   /* 0x04: the function sets it after its preparations in the first frame */
    b8 isActive;                    /* 0x05 */
};

/* How a bar slides into the picture and out again. The way for each frame gets shorter with every frame, and once more when
 * the bar has gone too far and turns round. */
struct SlideState {
    u8 isShown, wasShown;
    f32 target;                     /* 0x04: 0 or 1 */
    f32 speed;                      /* 0x08: change of level for each frame */
    u8 isRising, wasRising;         /* 0x0C */
};

/* A bar with help ("pm_help", "pm_gmhelp"). */
struct SlidingBar {
    UiLayout *layout;
    f32 end;                        /* 0x04: the last frame of the animation; it always stands there */
    f32 level;                      /* 0x08: 0 outside, 1 inside; can go a little further */
    SlideState state;               /* 0x0C */
};

/* The window at the bottom ("pm_window") with a text about the chosen entry. Two places for the text take turns. */
struct PauseMonitor {
    UiLayout *layout;
    f32 end;
    f32 level;
    struct State : SlideState {
        s32 window[2];              /* 0x1C: a window of WindowManager_open, or -1 */
        s32 current;                /* 0x24: which of the two */
    } state;                        /* 0x0C */
};

/* The display "pm_stat": lives, coins and the monkeys that are left. */
struct PauseStatus {
    UiLayout *layout;
    s32 lives[2];                   /* 0x04: parts for digits, the highest first */
    s32 coins[4];                   /* 0x0C */
    s32 monkeys;                    /* 0x1C: the digit of a number below 10, in the middle */
    s32 monkeysTens, monkeysOnes;   /* 0x20 */
    s32 monkeysLabel;               /* 0x28: the word in front of the number ("noko_mes") */
    s32 monkeysUnit;                /* 0x2C: the word behind it ("hiki"), one form for one and one for several */
    s32 windows[STATUS_WINDOWS];    /* 0x30: the pieces of the window behind them */
    f32 end;                        /* 0x78: from here on as SlidingBar and SlideState */
    f32 level;
    u8 isShown, wasShown;
    f32 target;                     /* 0x84 */
    f32 speed;
    u8 isRising, wasRising;         /* 0x8C */
};

/* The blue rings behind the entries. One light runs through 60 frames of the animation, each ring is one frame behind the one
 * before. */
struct BlueRings {
    UiLayout *layouts[BLUE_RINGS];
    s32 pad40[16];
    f32 period;                     /* 0x80: frames of the animation */
    f32 time;
};

/* The entries of the first page ("pm_br_menu"). A full turn is 60 frames of the animation, one entry 12. */
struct MainRing {
    enum { ENTRIES = 5 };

    UiLayout *layouts[ENTRIES];
    s32 angle;                      /* 0x14: 0 to 59 */
    s32 frames;                     /* 0x18: how long it still turns */
    b8 isTurning;
    b8 turnsLeft;                   /* angle grows, the choice goes down */
    s32 chosen;                     /* 0x20: PauseEntry */
};

/* The entries of the page for quitting ("pm_br_yesno"). Also 60 for a full turn, two for each frame. */
struct QuitRing {
    enum { MOST = 3 };

    UiLayout *layouts[MOST];
    f32 end;                        /* 0x0C: set, not read */
    s32 angle;
    s32 frames;                     /* 0x14: the angle that is left to turn */
    b8 isTurning;
    b8 turnsLeft;
    s32 chosen;                     /* 0x1C: QuitEntry */
    s32 count;                      /* 0x20: 2 or 3 */
};

/* What the player has of the costumes 1 to 7, copied at once. */
struct CostumeList {
    Owned state[COSTUMES];
};

/* The costumes ("pm_br_cossel_b" for the boy, "_g" for the girl). A full turn is 63, one costume 9. Costumes that the player
 * does not have are shown as a question mark and skipped. */
struct CostumeRing {
    UiLayout *layouts[COSTUMES];
    s32 step;                       /* 0x1C: by how many places it turns */
    s32 angle;                      /* 0x20 */
    s32 frames;                     /* 0x24 */
    b8 isTurning;
    b8 turnsLeft;
    s32 chosen;                     /* 0x2C */
    CostumeList costumes;           /* 0x30: a copy: ITEM_OWNED or not */
    s32 pad4C;
};

/* The name of the chosen costume or gadget ("pm_csname", "pm_gmname"): a picture for each frame of the animation. A new name
 * begins large and dark at the side and moves to its place. */
struct PauseName {
    UiLayout *layout;
    b8 isShown;                     /* 0x04 */
    f32 speed;                      /* 0x08 */
    f32 size;                       /* 0x0C: goes to 1 */
    f32 offset;                     /* 0x10: goes to 0 */
    u8 isRising, wasRising;         /* 0x14 */
    s32 chosen;                     /* 0x18: whose name it is */
};

/* The headline ("pm_title"). */
struct PauseTitle {
    UiLayout *layout;
    s32 exitMessage;                /* 0x04: the part "exit_mes", a question */
    b8 showsExitMessage;            /* 0x08: only on the page for quitting */
};

/* The model of an object in a menu, as far as it is used here. */
struct MenuModel {
    u8 pad00[0x30];
    b8 isVisible;
    u8 pad31[0xFC - 0x31];
    void *animator;                 /* 0xFC */

    /* matching device: stored as a u8, which the compiler takes for a store that may change any variable. */
    void show(s32 on) { (u8 &)isVisible = on; }
};

/* Four rows of a matrix. */
struct ModelMatrix {
    u128 row[4];

    ModelMatrix() {}
    ModelMatrix(const ModelMatrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

/* The gadgets as models on a ring. The angles are radians. */
struct GadgetRing {
    s32 owned[GADGETS];             /* 0x00 */
    u8 pad1C[0x30 - 0x1C];
    MenuModel *models[GADGETS];     /* 0x30 */
    MenuModel *remoteControl;       /* 0x4C: "gm_b_rcc_prop", the remote control of the car (probably), beside it */
    ModelMatrix place;              /* 0x50: where the models are made */
    f32 angle[GADGETS];             /* 0x90 */
    f32 target[GADGETS];            /* 0xAC: each angle goes there, three tenths of the way in each frame */
    u8 isTurning;                   /* 0xC8: for one frame */
    u8 turnsLeft;
    s32 chosen;                     /* 0xCC: PauseGadget */
    s32 delay;                      /* 0xD0: frames until it turns on, past a gadget that the player does not have */
    f32 floating[GADGETS];          /* 0xD4: the phase of the small movement up and down, 0 to 3.14 */
    f32 shade[GADGETS];             /* 0xF0: 0 for the chosen one, 0.6 for the others: how dark it is */
    u8 pad10C[0x180 - 0x10C];
};

/* The object that the list of tasks of the stage calls. Its class has eight virtual functions; only the last three are its own. */
struct PauseMenuTask {
    const void *vtable;
    s32 frames;                     /* 0x04: how long the menu is open, at most 128: the scene behind it changes meanwhile */
};

extern "C" {
extern s32 pauseMenu_request;                   /* 006925C0: PauseRequest */
extern PauseStep pauseMenu_step;                /* 006925C8 */
extern Pointer *pauseMenu_pointer;
extern SlidingBar *pauseMenu_help;              /* "pm_help": which button does what */
extern SlidingBar *pauseMenu_gadgetHelp;        /* "pm_gmhelp": the same for the page of the gadgets */
extern PauseMonitor *pauseMenu_monitor;
extern PauseStatus *pauseMenu_status;
extern BlueRings *pauseMenu_blueRings;
extern MainRing *pauseMenu_mainRing;
extern QuitRing *pauseMenu_quitRing;
extern CostumeRing *pauseMenu_costumeRing;
extern PauseName *pauseMenu_costumeName;
extern GadgetRing *pauseMenu_gadgetRing;
extern PauseTitle *pauseMenu_title;
extern PauseName *pauseMenu_gadgetName;
extern OptionsMenu *pauseMenu_options;

/* What other files call. */
void pauseMenu_create();
void pauseMenu_destroy();
void pauseMenu_open(s32 request);
s32 pauseMenu_isOpen();
PauseMenuTask *pauseMenu_getTask();

/* The steps, in the order of the pages. */
void pauseMenu_start();
void pauseMenu_waitForRequest();
void pauseMenu_openMain();
void pauseMenu_chooseMain();
void pauseMenu_enterPage();
void pauseMenu_returnToMain();
void pauseMenu_closeFromMain();
void pauseMenu_enterQuit();
void pauseMenu_chooseQuit();
void pauseMenu_leaveQuit();
void pauseMenu_closeFromQuit();
void pauseMenu_quitStage();
void pauseMenu_enterOptions();
void pauseMenu_runOptions();
void pauseMenu_leaveOptions();
void pauseMenu_closeFromOptions();
void pauseMenu_enterCostumes();
void pauseMenu_chooseCostume();
void pauseMenu_leaveCostumes();
void pauseMenu_closeFromCostumes();
void pauseMenu_openGadgets();
void pauseMenu_enterGadgets();
void pauseMenu_chooseGadget();
void pauseMenu_leaveGadgets();
void pauseMenu_closeFromGadgets();

/* Sends the pointer to the middle of a part of a layout, with an offset. */
void pauseMenu_pointAt(UiLayout *layout, s32 part, s128 offset, f32 speed);
s32 pauseMenu_countCostumes();

void pauseMenu_runConstructors();
void pauseMenu_runDestructors();

/* The parts of the menu. ..._update draws one and moves it on by a frame. */
void PauseHelp_update(SlidingBar *self, u8 show);
void PauseGadgetHelp_update(SlidingBar *self, u8 show);
void PauseMonitor_destruct(PauseMonitor *self);
void PauseMonitor_showText(PauseMonitor *self, const char *key);
void PauseMonitor_update(PauseMonitor *self, u8 show);
void PauseStatus_construct(PauseStatus *self);
void PauseStatus_update(PauseStatus *self, u8 show);
void BlueRings_construct(BlueRings *self);
void BlueRings_destruct(BlueRings *self);
void BlueRings_update(BlueRings *self, f32 opacity);
void MainRing_construct(MainRing *self);
void MainRing_destruct(MainRing *self);
void MainRing_update(MainRing *self, f32 opacity, f32 size);
s32 MainRing_readInput(MainRing *self);
void QuitRing_construct(QuitRing *self);
void QuitRing_destruct(QuitRing *self);
void QuitRing_update(QuitRing *self, f32 opacity, f32 size);
void QuitRing_readInput(QuitRing *self);
void CostumeRing_construct(CostumeRing *self);
void CostumeRing_destruct(CostumeRing *self);
void CostumeRing_update(CostumeRing *self, f32 opacity, f32 size);
void CostumeRing_readInput(CostumeRing *self);
s32 CostumeRing_countSteps(CostumeRing *self, s32 from, u8 forward);
void CostumeName_show(PauseName *self, u32 costume, u8 again);
void CostumeName_update(PauseName *self, f32 opacity);
void GadgetRing_construct(GadgetRing *self);
void GadgetRing_destruct(GadgetRing *self);
void GadgetRing_open(GadgetRing *self, s32 chosen);
void GadgetRing_update(GadgetRing *self, f32 size, f32 unused);
void GadgetRing_readInput(GadgetRing *self);
void GadgetName_show(PauseName *self, u32 gadget, u8 again);
void GadgetName_update(PauseName *self, f32 opacity);
void PauseTitle_update(PauseTitle *self, f32 opacity);
void PauseTitle_setPage(PauseTitle *self, f32 page);
void PauseMenuTask_run(PauseMenuTask *self);
void PauseMenuTask_destruct(PauseMenuTask *self);
void PauseMenuTask_delete(PauseMenuTask *self);

/* Functions of other files that several sources of the menu use. */
void StepRunner_change(PauseStep *step, void (*next)());
f32 StepRunner_increase(PauseStep *step, f32 value, f32 change, f32 most);    /* value + change, but not more than most */
f32 StepRunner_decrease(PauseStep *step, f32 value, f32 change, f32 least);   /* value - change, but not less than least */
void sound_play(const simd::Octaword &name);     /* plays a sound */
void screen_ignoreDelay();           /* tells the renderer something for this frame; every step calls it while the menu is open */
s32 MenuKeys_get(MenuPad *pad, s32 repeat);
extern MenuPad menuKeys[2];
extern PadState pads_states[2];
extern PlayerStatus playerStatus;
}

/* A text as a name of 32 bytes, for playSound and the tables of named values. */
struct NameText {
    char text[32];
} __attribute__((aligned(16)));

static inline simd::Octaword copyName(const NameText &text)
{
    return (const simd::Octaword &)text;
}

#define NAME(string) copyName(({ static const NameText constant = {string}; &constant; })[0])

/* Goes on with another step. */
#define goTo(next) StepRunner_change(&pauseMenu_step, next)

/* Whether one of the buttons went down in this frame. */
static inline b8 pressed(u32 button)
{
    return (pads_states[0].pressed & button) != 0;
}

static inline b8 pressed(const PadState *pad, u32 button)
{
    return (pad->pressed & button) != 0;
}

#endif

#endif
