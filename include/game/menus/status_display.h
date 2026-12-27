#ifndef GAME_MENUS_STATUS_DISPLAY_H
#define GAME_MENUS_STATUS_DISPLAY_H

#include "game/menus/parts.h"
#include "game/menus/status_energy.h"

/*
 * What is on the screen during play besides the energy (status_energy.h) and the gadgets on the four buttons
 * (gadget_buttons): fourteen small displays, each a class with one or two layouts.
 *
 *   ChipCounter       "info_gchip"            the chips of the player
 *   MonkeyCounter     "info_rest_saru"        the monkeys that are left to catch
 *   LifeCounter       "info_rest_player"      the lives
 *   ShellDisplay      "info_shell"            the kinds of shells of the slingshot
 *   SlingSight        "p_sight"               the sight of the slingshot
 *   RadarDisplay      "saru_rader"            what the monkey radar has found
 *   SwimGauge         "ui_swimgauge"          the air that is left under water (probably)
 *   RobotDisplay      "ui_rob_..."            aim, boost and warnings in the robot of the player
 *   RadarPicture      "sc_subcam"             the small screen of the monkey radar
 *   CaughtNames       "ui_getyou"             the names of the monkeys that were just caught
 *   CookieCrumbs      "ui_cs_biscuitcrush"    a cookie of the energy breaks
 *   FreePlaySign      "info_freeplay"         the sign of the free play
 *   StageClock        "ui_time_start", "info_time"   countdown and clock of the time attack
 *   FirstPersonHelp   "selfcam_help"          help for L1 and L2 while the player looks around
 *
 * stageDisplays_create makes them when a stage begins and stageDisplays_delete deletes them. StageDisplaysTask_run calls the
 * update function of each once in a frame, then the draw function. While the game is paused it only draws.
 *
 * Three counters slide into the picture when their value changes, stay for DISPLAY_FRAMES frames and slide out again. The
 * shells are there while the slingshot is in the hand, and slide out at once afterwards. The slide is the animation of the
 * layout: frame 0 is inside, the last frame is outside. All of them are as opaque as the display of the energy
 * (StatusEnergy_opacity), so StatusEnergy_fadeTo hides them too.
 */

enum {
    DISPLAY_FRAMES = 240,           /* how long a counter stays in the picture */
    MAX_CHIPS = 9999,
    MAX_SHOWN = 99                  /* lives and monkeys above it are shown as 99 */
};

struct ChipCounter {
    enum { DIGITS = 4, PARTS = 6 };

    UiLayout *layout;               /* 0x00 */
    b8 isLeaving;                   /* 0x04: it slides out, or is outside */
    b8 isRising;                    /* 0x05: the number was last counted up, not down */
    f32 length;                     /* 0x08: of the slide, frames */
    u8 digits[DIGITS];              /* 0x0C: in the frame before, thousands first */
    f32 offsets[PARTS];             /* 0x10: moves chip, x and the digits up (negative) while it slides in */
    f32 jumps[DIGITS];              /* 0x28: 1 when a digit changes, then quickly back to 0: moves and stretches it */
    f32 frames;                     /* 0x38: how long it is in the picture; above DISPLAY_FRAMES it slides */
    f32 slide;                      /* 0x3C: frame of the slide */
    f32 offsetEnd;                  /* 0x40: where the offsets stop: 0, or 0.03 in a shop, until the counter is outside again */
    s32 shown;                      /* 0x44: the number it shows; it follows the real one by 1 in each frame */
    s8 chip, times;                 /* 0x48: parts "chip" and "x" */
    s8 numbers[DIGITS];             /* 0x4A: "num0" to "num3" */
};

/* sizeof is 0x50. */

/*
 * Up to four monkeys as pictures, more as a picture and a number. When one is left, it says so with a text that pulses and
 * with the jingle "Last_One".
 */
struct MonkeyCounter {
    enum { PICTURES = 4, MONKEY_LOOP = 90, PULSE_LOOP = 48 };
    enum State { SLIDES_IN, STAYS, SLIDES_OUT, OUTSIDE };

    UiLayout *layout;               /* 0x00 */
    b8 unknown_04;                  /* 0x04: only set: 1 at first, 0 when the number changes */
    s32 state;                      /* 0x08: State */
    f32 frames;                     /* 0x0C: how long it stays already */
    f32 slide;                      /* 0x10: frame of the slide */
    f32 length;                     /* 0x14: 60 */
    f32 restY;                      /* 0x18: where the animation puts the layout when it is outside */
    s32 monkeys[PICTURES];          /* 0x1C: "saru0" to "saru3" */
    s32 specter;                    /* 0x2C: "specter", in the place of the first monkey in some stages */
    s32 text;                       /* 0x30: "nokori" (left): picture 0 for some, 1 for the last one */
    s32 times;                      /* 0x34: "xxx" */
    s32 numbers[2];                 /* 0x38: "num0", "num1" */
    s32 pulse;                      /* 0x40: frame of the pulse for the last monkey, 0 to 47 */
    s32 tens, ones;                 /* 0x44 */
    s32 lastEffect;                 /* 0x4C: "lastFx", flies in for the last monkey */
    s32 unknown_50;                 /* 0x50: only set to 0 */
    s32 monkeyFrames[PICTURES];     /* 0x54: frame of the animation of each monkey */
    f32 textScale;                  /* 0x64: 0 to 1 while it slides in, then 2 at each beat and back to 1 */
    f32 monkeyScale;                /* 0x68: the same for the last monkey, 10 frames later */
    b8 jinglePlayed;                /* 0x6C */
    b8 isDone;                      /* 0x6D: it was in the picture once and is outside again */
};

/* sizeof is 0x70. */

struct LifeCounter {
    UiLayout *layout;               /* 0x00 */
    b8 isLeaving;                   /* 0x04 */
    f32 frames;                     /* 0x08: as in ChipCounter */
    f32 slide;                      /* 0x0C */
    f32 length;                     /* 0x10 */
    s32 numbers[2];                 /* 0x14: "num0", "num1" */
    s8 digits[2];                   /* 0x1C: tens, ones */
    f32 jumps[2];                   /* 0x20 */
};

/* sizeof is 0x28. */

/*
 * The three kinds of shells with their numbers. It is in the picture while the slingshot is the gadget in the hand; the chosen
 * kind is bright.
 */
struct ShellDisplay {
    enum { KINDS = 3, FLASH_LOOP = 180 };

    UiLayout *layout;               /* 0x00 */
    b8 isLeaving;                   /* 0x04 */
    f32 frames;                     /* 0x08: DISPLAY_FRAMES while it is needed, so that it slides out at once afterwards */
    f32 slide;                      /* 0x0C */
    f32 length;                     /* 0x10 */
    s32 flash;                      /* 0x14: counts up; at 0 the chosen kind is twice as bright for one frame */
    s8 bases[KINDS];                /* 0x18: "base_00", "base_02", "base_01" */
    s8 endless[KINDS];              /* 0x1B: "mugen_01", "mugen_03", "mugen_02": the sign for "no limit" */
    s8 numbers[2];                  /* 0x1E: "figure_02", "figure_03" of kinds 1 and 2 */
    s8 lastKind;                    /* 0x20: the kind that was chosen in the frame before */
    f32 brightness[KINDS];          /* 0x24: 2 when a kind is chosen, then 1; the others 0.2 */
    b8 isForced;                    /* 0x30: ShellDisplay_force was called since the last update */
    b8 forcedOn;                    /* 0x31 */
};

/* sizeof is 0x34. */

/* The four parts of the sight close in while the player draws the slingshot. They blink when it is fully drawn. */
struct SlingSight {
    enum { BLINK_LOOP = 10 };

    UiLayout *layout;               /* 0x00 */
    f32 length;                     /* 0x04 */
    f32 power;                      /* 0x08: 0 to 1: which part of the animation is shown */
    s8 parts[4];                    /* 0x0C: "aim00" to "aim03" */
    s32 blink;                      /* 0x10: 0 to 9 */
    b8 wasSet;                      /* 0x14: the power was set in this frame */
    b8 isShown;                     /* 0x15 */
    f32 size;                       /* 0x18: 0.6 after a shot, then back to 1 */
};

/* What the radar points to. */
enum RadarTarget {
    RADAR_OFF = 0,
    RADAR_MONKEY = 1,
    RADAR_NOTHING = 2,              /* the display keeps its state but is not drawn */
    RADAR_MECHA_3 = 3,              /* two kinds of things that are not monkeys, right and left half of "ui_b_mecha" */
    RADAR_MECHA_4 = 4,
    RADAR_BANANA = 5                /* the picture "info_banana" alone; comes from another place, ApeCostume_showSpot */
};

struct RadarDisplay {
    s32 target;                     /* 0x00: RadarTarget, for the next update; draw sets it to 0 */
    s32 drawnTarget;                /* 0x04: what update took from it */
    f32 opacity;                    /* 0x08 */
    UiLayout *layout;               /* 0x0C: "saru_rader" */
    s32 face;                       /* 0x10: "r_saru": the face of a monkey or the picture of a mecha */
    s32 help[4];                    /* 0x14: "but_l1", "but_l2", "help_mes", "help_base": slide in from the left */
    f32 level;                      /* 0x24: 0 closed, 1 open */
    f32 wave;                       /* 0x28: radians, from pi down to 0: the picture pulses with its sine */
    b8 isBeat;                      /* 0x2C: a new wave began: the picture is bright for one frame */
    UiLayout *banana;               /* 0x30: "info_banana" */
    f32 bananaTime;                 /* 0x34: only set to 0 */
    f32 bananaLength;               /* 0x38 */
};

/* sizeof is 0x3C. */

struct SwimGauge {
    UiLayout *layout;               /* 0x00 */
    f32 length;                     /* 0x04 */
    f32 used;                       /* 0x08: 0 all the air is there, 1 none */
    f32 level;                      /* 0x0C: 0 outside of the picture, 1 inside */
    f32 y;                          /* 0x10: StageDisplaysTask_run moves it down with the counter of the monkeys */
    s32 face, mask;                 /* 0x14: "s_face", "s_mask" */
    f32 faceTime;                   /* 0x1C */
    b8 isShown;                     /* 0x20: for this frame */
    s32 sinceWarning;               /* 0x24: frames */
    s32 pulses;                     /* 0x28: how many vibrations of the controller are still to come */
};

/* The layouts of the display of the robot, in the order of its slots. */
enum RobotPart {
    ROBOT_ENEMY_DATA,               /* "ui_rob_enemyData": number beside the enemy */
    ROBOT_BOOST,                    /* "ui_rob_boostgauge" */
    ROBOT_AIM,                      /* "ui_rob_aim" */
    ROBOT_OVERHEAT,                 /* "ui_rob_overheat" */
    ROBOT_TARGET,                   /* "ui_rob_target" */
    ROBOT_WARNING,                  /* "ui_rob_warning" */
    ROBOT_ARROW_RIGHT,              /* "ui_rob_arrowr" */
    ROBOT_ARROW_LEFT,               /* "ui_rob_arrowl" */
    ROBOT_PARTS
};

/* The robot calls a function for each part that it wants to see in this frame; draw takes all of them back. */
struct RobotDisplay {
    enum { DIGITS = 5, LAYER = 23 };

    f32 targetX, targetY;           /* 0x00: of the enemy, from the middle of the screen */
    f32 red, green, blue;           /* 0x08: of the aim and the target */
    s32 numbers[DIGITS];            /* 0x14: "s_enemyNum1" to "s_enemyNum5" */
    s32 digits[DIGITS];             /* 0x28: what they show */
    f32 aimX, aimY;                 /* 0x3C */
    UiLayout *layouts[ROBOT_PARTS]; /* 0x44: 0 if the data has none */
    b8 isShown[ROBOT_PARTS];        /* 0x64 */
    f32 levels[ROBOT_PARTS];        /* 0x6C: 0 to 1: only used by the boost and the target */
    f32 times[ROBOT_PARTS];         /* 0x8C: frame of the animation: the others */
};

/* sizeof is 0xAC. */

/* What is on the screen of the radar. */
enum RadarPictureMode {
    PICTURE_LIVE = 2,               /* the monkey, after 4 frames with noise */
    PICTURE_NOISY = 3,              /* the same screen with half transparent noise, without the sign "s_live" */
    PICTURE_NOISE = 4               /* noise alone. 0 and 1 show a monkey behind the noise */
};

/* The small screen of the monkey radar. The scene with the monkey itself is drawn elsewhere. */
struct RadarPicture {
    UiLayout *layout;               /* 0x00 */
    f32 slide;                      /* 0x04: 0 outside, length inside */
    f32 length;                     /* 0x08 */
    b8 isShown;                     /* 0x0C */
    s32 mode;                       /* 0x10: RadarPictureMode */
    s32 lastMode;                   /* 0x14: -1 at first */
    f32 unknown_18;                 /* 0x18: 1 while it is shown, nothing reads it here */
    s32 noise, monkey, live, screen; /* 0x1C: "s_noise", "s_saru", "s_live", "s_screen" */
    f32 noisePicture;               /* 0x2C: 0 to 3, by chance in each frame */
    s32 liveFrames;                 /* 0x30: how long the mode is PICTURE_LIVE */
};

/* Up to five names under each other, each for 180 frames. Their texts are in caughtNames_texts. */
struct CaughtNames {
    enum { LINES = 5 };

    UiLayout *layouts[LINES];       /* 0x00: one behind each name */
    f32 length[LINES];              /* 0x14 */
    f32 time[LINES];                /* 0x28 */
    f32 framesLeft[LINES];          /* 0x3C */
};

struct CookieCrumbs {
    UiLayout *layout;               /* 0x00 */
    f32 length;                     /* 0x04 */
    f32 time;                       /* 0x08 */
    b8 isRunning;                   /* 0x0C */
    s32 cookie;                     /* 0x10: which cookie breaks, 0 to 4 */
};

struct FreePlaySign {
    UiLayout *layout;               /* 0x00 */
    f32 length;                     /* 0x04 */
    f32 time;                       /* 0x08 */
};

/* Exists in every stage, but does something only in the time attack ("game_mode" is 3). */
struct StageClock {
    enum { DIGITS = 5 };

    b8 isTimeAttack;                /* 0x00: without it there are no layouts */
    UiLayout *countdown;            /* 0x04: "ui_time_start": 3, 2, 1, start */
    UiLayout *clock;                /* 0x08: "info_time" */
    f32 countdownLength;            /* 0x0C */
    f32 clockLength;                /* 0x10 */
    f32 countdownTime;              /* 0x14 */
    f32 clockTime;                  /* 0x18 */
#ifdef VERSION_SCES_53642
    f32 soundTime;                  /* 0x1C: counts for the sounds in the European editions, where the pictures run faster */
#endif
    s32 numbers[DIGITS];            /* 0x1C, PAL 0x20: "cupnum4" to "cupnum0": tenths, seconds, minutes */
};

/* sizeof is 0x30, on PAL 0x34. */

/* What FirstPersonHelp_show is asked for. */
enum FirstPersonHelpMode {
    HELP_NO_L1 = 0,                 /* L1 was pressed, but the camera cannot turn behind the player now */
    HELP_NO_L2 = 1,                 /* L2 was pressed, but the player cannot look around now */
    HELP_OPEN = 2,                  /* the player begins to look around: both buttons, L2 blinks */
    HELP_CLOSE = 3                  /* the player stops: it slides out */
};

struct FirstPersonHelp {
    enum { REFUSAL_FRAMES = 60 };

    UiLayout *layout;               /* 0x00 */
    s32 framesLeft;                 /* 0x04: for the two refusals */
    s32 blink;                      /* 0x08: 0 to 23, for HELP_OPEN */
    b8 isShown;                     /* 0x0C */
    s32 mode;                       /* 0x10: FirstPersonHelpMode */
    f32 below;                      /* 0x14: how far it is below its place; the refusals leave this way */
    f32 left;                       /* 0x18: how far it is left of its place: 0.3 is outside */
    b8 isLocked;                    /* 0x1C: show does nothing. stageDisplays_create sets it to 0, nothing to 1 */
};

/* sizeof is 0x20. */

extern "C" {
/* More of StatusEnergy (status_energy.h). */
f32 StatusEnergy_opacity(StatusEnergy *self);
void StatusEnergy_setEnergy(StatusEnergy *self, f32 energy);
void StatusEnergy_setFormEnergy(StatusEnergy *self, u8 atOnce, f32 energy);
void StatusEnergy_enlargeQuickIcon(StatusEnergy *self);
struct Place StatusEnergy_placeOfCookie(StatusEnergy *self, s32 cookie);

void ChipCounter_update(ChipCounter *self);
void ChipCounter_draw(ChipCounter *self);
void ChipCounter_add(ChipCounter *self, s32 chips);
void ChipCounter_set(ChipCounter *self, s32 chips);

void MonkeyCounter_update(MonkeyCounter *self);
void MonkeyCounter_draw(MonkeyCounter *self);
void MonkeyCounter_set(MonkeyCounter *self, s32 left);
f32 MonkeyCounter_offsetY(MonkeyCounter *self);

void LifeCounter_update(LifeCounter *self);
void LifeCounter_draw(LifeCounter *self);
void LifeCounter_set(LifeCounter *self, s32 lives);
void LifeCounter_add(LifeCounter *self, s32 lives);

void ShellDisplay_update(ShellDisplay *self);
void ShellDisplay_draw(ShellDisplay *self);
void ShellDisplay_force(ShellDisplay *self, s32 on);

void SlingSight_update(SlingSight *self);
void SlingSight_draw(SlingSight *self);
/* The numbers named "unused" are passed by the callers, but the functions do not read them. */
void SlingSight_setPower(SlingSight *self, f32 power, f32 unused);
void SlingSight_onShot(SlingSight *self, s32 unusedShell);
void SlingSight_setShown(SlingSight *self, s32 on);

void RadarDisplay_set(RadarDisplay *self, s32 target, f32 opacity, f32 unused);
void RadarDisplay_update(RadarDisplay *self);
void RadarDisplay_draw(RadarDisplay *self);

void SwimGauge_show(SwimGauge *self, f32 air);
void SwimGauge_update(SwimGauge *self);
void SwimGauge_draw(SwimGauge *self);

/* The arguments are the data of the layouts, RobotHud_construct_base finds them; 0: the robot does not have this part. */
void RobotDisplay_load(RobotDisplay *self, void *enemyData, void *boost, void *aim, void *overheat, void *target,
                       void *warning, void *arrowRight, void *arrowLeft);
void RobotDisplay_unload(RobotDisplay *self);
void RobotDisplay_showTarget(RobotDisplay *self, f32 level, f32 x, f32 y);
void RobotDisplay_setColor(RobotDisplay *self, f32 red, f32 green, f32 blue);
void RobotDisplay_showWarning(RobotDisplay *self);
void RobotDisplay_showRightArrow(RobotDisplay *self);
void RobotDisplay_showLeftArrow(RobotDisplay *self);
void RobotDisplay_showAim(RobotDisplay *self, f32 x, f32 y);
void RobotDisplay_showDistance(RobotDisplay *self, f32 distance);
void RobotDisplay_showBoost(RobotDisplay *self, f32 level);
void RobotDisplay_showOverheat(RobotDisplay *self);
void RobotDisplay_update(RobotDisplay *self);
void RobotDisplay_draw(RobotDisplay *self);

void RadarPicture_reset(RadarPicture *self);
void RadarPicture_setMode(RadarPicture *self, s32 mode, f32 unused);
void RadarPicture_update(RadarPicture *self);
void RadarPicture_draw(RadarPicture *self);

void CaughtNames_show(CaughtNames *self, s32 monkey);
void CaughtNames_update(CaughtNames *self);
void CaughtNames_draw(CaughtNames *self);

void CookieCrumbs_start(CookieCrumbs *self, s32 cookie, u8 isWholeCookie);
void CookieCrumbs_update(CookieCrumbs *self);
void CookieCrumbs_draw(CookieCrumbs *self);

void FreePlaySign_update(FreePlaySign *self);
void FreePlaySign_draw(FreePlaySign *self);

void StageClock_startCountdown(StageClock *self);
void StageClock_update(StageClock *self);
void StageClock_draw(StageClock *self);

void FirstPersonHelp_show(FirstPersonHelp *self, s32 mode);
void FirstPersonHelp_update(FirstPersonHelp *self);
void FirstPersonHelp_draw(FirstPersonHelp *self);
}

#endif
