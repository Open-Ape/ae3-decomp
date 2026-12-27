#ifndef GAME_MENUS_OPTIONS_H
#define GAME_MENUS_OPTIONS_H

/*
 * The options of the pause menu: three pages with rows, and two screens that open from the third page. The same object is
 * used from the title screen. It shows and changes the settings; other files read them (see the list below).
 *
 *   order of the pages:   sound  <- L1 -  general  - R1 ->  screen  - accept ->  screen position, brightness
 *
 * How it is used: OptionsMenu_open, then in each frame OptionsMenu_draw, OptionsMenu_update and one of the functions for the
 * input (accept, cancel, previousPage, nextPage, moveUp, moveDown, chooseLeft, chooseRight, centerPicture). When accept or
 * cancel returns 1 the caller calls OptionsMenu_close and goes on until OptionsMenu_isClosed. The pause menu keeps its object
 * in pauseMenu_options and does this in pauseMenu_enterOptions (opening), pauseMenu_runOptions (input), pauseMenu_leaveOptions
 * and pauseMenu_closeFromOptions (closing).
 *
 * ---- The settings ----------------------------------------------------------------------------------------------------------
 *
 * They are kept by name in the table of the saved play status: getGameValues() returns it (gameValues). An entry has no fixed
 * address; read it with Variables_getNumber(table, name) (a number) or Variables_getText(result, table, name) (a text or a vector) and
 * write it with Variables_setNumber and Variables_setText. A change counts at once, also if the player leaves with "cancel"; only
 * screen_displace gets its old value back when its screen is left in that way.
 *
 *   name                 page, row   values                                        after a reset (playStatus_setDefaultOptions)
 *   ruby_flag            general 0   1 small kana above Chinese characters, 0 not  1   (the row exists only in the Japanese version)
 *   subtitle_flag        general 1   1 subtitles, 0 none                           1; US and European version: 0 if language_isEuropean is set
 *                                                                                      (a European language), else 1
 *   vibration_flag       general 2   1 vibration, 0 none                           1
 *   quick_costume_flag   general 3   1 quick change of the costume, 0 not          0
 *   quick_mecha_flag     general 4   1 quick choice of the gadgets, 0 not          1
 *   sound_output_method  sound 0     "stereo", "monaural" or "dolby"               "stereo"
 *   bgm_volume           sound 1     float 0.0 to 1.0 in steps of 0.1: music       0.7
 *   se_volume            sound 2     float 0.0 to 1.0 in steps of 0.1: sounds      0.7
 *   listen_point         sound 3     "camera" or "player": where the ear is        "camera"
 *   reverse_vaxis_flag   screen 0    1 up and down change places for the camera    0
 *                                    and for aiming, 0 normal
 *   wide_screen_flag     screen 1    1 widescreen (16:9), 0 normal (4:3)           0
 *   screen_displace      screen 2    vector: x and y from -0.8 to 0.8 in steps     0, 0
 *                                    of 0.1; the picture moves by 10.1 times that
 *                                    many units of the display, rounded to 0 (Screen_present, each frame)
 *   screen_brightness    -           float; no row changes it: the brightness      1.0
 *                                    screen only shows a picture for adjusting
 *                                    the television
 *
 * All are saved on the memory card with the play status. In brackets: the addresses in the European and in the Japanese version.
 *
 *   getGameValues and gameValues     the function and the table (0x002717FC, 0x0073FC10; 0x0026ADA4, 0x0071C350)
 *   isWideScreen (0x00649DC8)          s32, the shape of the screen in use: 1 widescreen, 0 normal (0x0064A188; 0x00669038).
 *                                    screen_readShape (0x00284014; 0x0027D614) sets it from wide_screen_flag: at each left or
 *                                    right in this menu and after a reset. At the start of the game screen_create sets it from
 *                                    preference_prefer_wide, the entry "my:prefer_wide" of the start configuration. Who changes only this
 *                                    variable loses the change at the next call; who changes only the setting has to call
 *                                    screen_readShape. The function MpegDemoScene_begin reads the setting itself.
 *   D_00697F34 (float)               bgm_volume, read once by sound_getBgmVolumeOption; D_00697D70 is 1 when it is valid.
 *
 * Who reads them: ruby_flag textSystem_readRubyFlag; subtitle_flag Subtitles_open; vibration_flag VibrationPlayer_apply; quick_costume_flag
 * Costume_isQuickChange, StatusEnergy_updateMain and the pause menu; quick_mecha_flag NormalCostume_canOpenQuickSelect; sound_output_method
 * SoundConfig_updateOutputMode; bgm_volume SoundConfig_getMusicVolume and sound_getBgmVolumeOption; se_volume SoundConfig_scaleDemoStreamC and its neighbours, SoundEffect_setVolume,
 * sound_getVolumeAt; listen_point SoundConfig_updateListener; reverse_vaxis_flag cameraScreen_aimViewfinder, cameraScreen_record, PlayerCameraBase_turnByPad, VehicleEntity_tank_drive;
 * screen_displace Screen_present. Nothing reads screen_brightness; it is only reset, saved and loaded.
 *
 * The language is not an option of this menu. It is in language_current (0x0063589C; 0x00624F04).
 */

#include "game/menus/parts.h"

/* Where the menu is (OptionsMenu::page). */
enum OptionsPage {
    OPTIONS_GENERAL_FIRST = 0,      /* the general page as it is opened: comes in together with the frame */
    OPTIONS_GENERAL = 1,            /* the general page after a change of the page */
    OPTIONS_SOUND = 2,
    OPTIONS_SCREEN = 3,
    OPTIONS_CLOSING = 4,
    OPTIONS_POSITION = 5,           /* moving the picture on the screen */
    OPTIONS_POSITION_END = 6,       /* going back from there to OPTIONS_SCREEN */
    OPTIONS_BRIGHTNESS = 7,         /* the test picture for the brightness */
    OPTIONS_BRIGHTNESS_END = 8
};

/* The rows of each page (OptionsMenu::row). The last two reset all settings and close the menu. */
enum {
    GENERAL_RUBY = 0,
    GENERAL_SUBTITLES = 1,
    GENERAL_VIBRATION = 2,
    GENERAL_QUICK_COSTUME = 3,
    GENERAL_QUICK_GADGET = 4,
    GENERAL_RESET = 5,
    GENERAL_RETURN = 6,

    SOUND_OUTPUT = 0,
    SOUND_MUSIC_VOLUME = 1,
    SOUND_EFFECT_VOLUME = 2,
    SOUND_LISTENER = 3,
    SOUND_RESET = 4,
    SOUND_RETURN = 5,

    SCREEN_CAMERA_AXIS = 0,
    SCREEN_SHAPE = 1,
    SCREEN_POSITION = 2,
    SCREEN_BRIGHTNESS = 3,
    SCREEN_RESET = 4,
    SCREEN_RETURN = 5,

#ifdef VERSION_SCPS_15096
    GENERAL_FIRST_ROW = GENERAL_RUBY
#else
    GENERAL_FIRST_ROW = GENERAL_SUBTITLES
#endif
};

/* The pictures of the menu (OptionsMenu::layouts). */
enum {
    LAYOUT_WINDOW = 0,              /* "pm_op_window" */
    LAYOUT_HELP = 1,                /* "pm_op_help": behind the explaining text */
    LAYOUT_PAGE_BUTTONS = 2,        /* "pm_op_lr" */
    LAYOUT_BASE = 3,                /* "pm_op_base": also the rows for reset and return */
    LAYOUT_ARROW = 4,               /* "pm_op_arrow": runs in a loop */
    LAYOUT_GENERAL = 5,             /* "pm_op_0" */
    LAYOUT_SOUND = 6,               /* "pm_op_1" */
    LAYOUT_SCREEN = 7,              /* "pm_op_2" */
    OPTIONS_LAYOUTS = 8
};

enum { VOLUME_BARS = 10 };

/* How bright the two answers of a row are. The chosen one goes to 1.0, the other one to 0.5; a new choice begins with 2.0. */
typedef struct AnswerLights {
    f32 left, right;
} AnswerLights;

/* sizeof is 0x1F0. */
typedef struct OptionsMenu {
    Pointer *pointer;               /* 0x000: belongs to the caller; 0 for none */
    s32 helpText;                   /* 0x004: handle of the text that explains the row */
    UiLayout *layouts[OPTIONS_LAYOUTS]; /* 0x008 */
    f32 layoutEnds[OPTIONS_LAYOUTS];    /* 0x028: last frame of each animation */
    f32 layoutTimes[OPTIONS_LAYOUTS];   /* 0x048: present frame */
    s32 r1Parts[2];                 /* 0x068: parts of LAYOUT_PAGE_BUTTONS: the arrow and the button R1 */
    s32 l1Parts[2];                 /* 0x070 */
    f32 r1Scale, r1ScaleStep;       /* 0x078: jumps to 3 when it is pressed and shrinks; 0 on the last page */
    f32 l1Scale, l1ScaleStep;       /* 0x080 */
    f32 swayPhase, swayPhase2;      /* 0x088: radians, of the small movement of both buttons */
    s32 generalParts[7];            /* 0x090: the part of each row, where the pointer goes to */
    AnswerLights generalLights[5];  /* 0x0AC: for each row; left is on (1), right is off (0) */
    f32 resetLight, returnLight;    /* 0x0D4 */
    s32 soundParts[6];              /* 0x0DC */
    f32 outputLights[3];            /* 0x0F4: stereo, monaural, dolby */
    f32 musicLights[VOLUME_BARS];   /* 0x100 */
    f32 effectLights[VOLUME_BARS];  /* 0x128 */
    AnswerLights listenerLights;    /* 0x150: camera, player */
    s32 screenParts[6];             /* 0x158 */
    AnswerLights cameraAxisLights;  /* 0x170: reversed (1), normal (0) */
    AnswerLights shapeLights;       /* 0x178: normal (0), wide (1) */
    f32 positionLight, brightnessLight; /* 0x180 */
    s32 page;                       /* 0x188: OptionsPage */
    s32 row;                        /* 0x18C */
    f32 oldDisplacement[4];         /* 0x190: screen_displace as it was, for cancel; a vector */
    UiLayout *positionLayouts[3];   /* 0x1A0: "pm_op_pos_arrow", "pm_op_pos_help", "pm_op_pos_line" */
    f32 positionEnds[3];            /* 0x1AC */
    f32 positionTimes[3];           /* 0x1B8 */
    UiLayout *brightnessLayouts[3]; /* 0x1C4: "pm_bright_saru", "pm_bright_help", "pm_bright_window" */
    f32 brightnessEnds[3];          /* 0x1D0 */
    f32 brightnessTimes[3];         /* 0x1DC */
    s32 pad1E8[2];

#ifdef __cplusplus
    OptionsMenu();                  /* loads all pictures; the caller has to set the pointer */
    ~OptionsMenu();
#endif
} OptionsMenu;

#ifdef __cplusplus
extern "C" {
#endif

void OptionsMenu_construct(OptionsMenu *self);
void OptionsMenu_destruct(OptionsMenu *self);
void OptionsMenu_open(OptionsMenu *self);
void OptionsMenu_close(OptionsMenu *self);
s32 OptionsMenu_isClosed(OptionsMenu *self);
/* Shows the text that explains the chosen row; with hide it only removes the old one. */
void OptionsMenu_showHelp(OptionsMenu *self, u8 hide);
f32 OptionsMenu_getLayoutTime(OptionsMenu *self, s32 layout);
void OptionsMenu_draw(OptionsMenu *self);
void OptionsMenu_update(OptionsMenu *self);
/* The input. accept and cancel return 1 when the menu is to be closed. */
s32 OptionsMenu_accept(OptionsMenu *self);
s32 OptionsMenu_cancel(OptionsMenu *self);
s32 OptionsMenu_centerPicture(OptionsMenu *self);
void OptionsMenu_previousPage(OptionsMenu *self);
void OptionsMenu_nextPage(OptionsMenu *self);
void OptionsMenu_moveUp(OptionsMenu *self);
void OptionsMenu_moveDown(OptionsMenu *self);
void OptionsMenu_chooseLeft(OptionsMenu *self);
void OptionsMenu_chooseRight(OptionsMenu *self);
/* Gives all settings their first values again. */
void OptionsMenu_resetSettings(OptionsMenu *self);

#ifdef __cplusplus
}
#endif

#endif
