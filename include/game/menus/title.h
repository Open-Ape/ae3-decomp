#ifndef GAME_MENUS_TITLE_H
#define GAME_MENUS_TITLE_H

#include "game/menus/add_task.h"
#include "game/menus/memory_card.h"
#include "game/menus/options.h"
#include "game/menus/title_field.h"

/*
 * The title with its menu: the logo and "press start" over running monkeys, then "new game", "continue", "options" and
 * "survival" (on a demo disc "quit"), each with what it needs: the input of a name, the memory card, the options.
 *
 * It is a list of tasks. "GameTitle" (Title_run) leads through everything; the others belong to a part of it:
 *
 *   TitleLogo        always: the logo falls down, bounces and swings
 *   Camera           if the backdrop has models: circles around the players and the monkeys
 *   BackGround       if it has none: a pattern of pictures that moves slowly
 *   ModeSelect       the title menu, ContinueSelect and SurvivalSelect the two smaller ones
 *
 * title_field.cpp creates it, and asks for `result` when no task is left.
 */

struct Vec4Lane;

/* Four floats in one register, with access to each of them. Arrays of it are constructed one by one, as retail does. */
struct Vec4 {
    u128 quad;

    Vec4() {}
    Vec4Lane operator[](s32 i);
};

/* An effect that was started: its place in the table of all effects, and a number that tells whether it is still the same. */
struct EffectHandle {
    s16 index, serial;

    EffectHandle() : index(-1), serial(-1) {}
    EffectHandle(const EffectHandle &h) : index(h.index), serial(h.serial) {}
};

/* The handle of a text on the screen; 0 is none. */
struct TextHandle {
    s32 value;

    TextHandle() : value(0) {}
};

/* An archive that is open; its path. */
struct Archive {
    char path[0x40];

    Archive(const char *path);
    ~Archive();
};

/* The input of a name or a password on the screen (original file text/text_input). */
struct TextInput {
    virtual ~TextInput();
    u8 pad004[0x238];
#ifndef VERSION_SCPS_15096
    u8 pad23C[0x28];                /* four members that are not in the Japanese version */
#endif
    u8 pad264[0xEC];
    s32 choice;                     /* which TextInputEntry the player ended it with; 0 if they left it */
#ifdef VERSION_SCPS_15096
    u8 pad354[0x2F4];               /* the older one has room for fewer characters */
#else
    u8 pad354[0x40C];
#endif
};

/* What the text input asks for and what it does with each answer. The first entry of a list is the question. Then the answers follow,
 * compared one after the other; the last one stands for any other text. */
struct TextInputEntry {
    const char *file, *answer;      /* a text to be typed in; without a file `answer` is the text itself, 0 is any text */
    s32 isAccepted;                 /* 0: the player has to try again */
    const char *messageFile, *message;  /* the text that is shown */
};

/* A person or a monkey: a model with skeleton and motions (original file models/puppet). sizeof is 0x180. */
struct Puppet {
    u8 pad00[0x40];
    Vec4 position;                  /* 0x40 */
    u8 pad50[0x5C];
    bool flagAC;                    /* 0xAC: false here; its meaning is unknown */
    u8 padAD[0x100 - 0xAD];
    f32 time;                       /* 0x100: of the motion that plays */
    u8 pad104[0x180 - 0x104];

    ~Puppet();
};

/* The slots of the pictures of the title. All are parts of the file "ui_title". */
enum TitleSlot {
    TITLE_CREDIT = 1,
    TITLE_PRO = 2,                  /* "ui_title_pro", only when the survival mode was cleared */
    TITLE_START = 3,                /* "press start" */
    TITLE_MENU = 4,                 /* the title menu: only the source of the next four */
    TITLE_MENU_ENTRY = 5,           /* 5 to 8 */
    TITLE_CONTINUE_MENU = 9,
    TITLE_CONTINUE_ENTRY = 10,      /* 10 to 12 */
    TITLE_CONTINUE_HELP = 13,       /* the help line; the survival menu shows it too */
    TITLE_SURVIVAL_MENU = 14,
    TITLE_SURVIVAL_WINDOW = 15,
    TITLE_SURVIVAL_ENTRY = 16       /* 16 and 17 */
};

/* The rows of the menus. */
enum TitleMenuRow { ROW_NEW_GAME = 0, ROW_CONTINUE = 1, ROW_OPTIONS = 2, ROW_SURVIVAL = 3, MENU_ROWS = 4 };
enum ContinueRow { ROW_PLAY_ON = 0, ROW_LOAD = 1, ROW_BACK = 2, CONTINUE_ROWS = 3 };
enum SurvivalRow { ROW_YES = 0, ROW_NO = 1, SURVIVAL_ROWS = 2 };

/* Which way the figures run. */
enum TitleChase { PLAYERS_CHASE_MONKEYS = 0, MONKEYS_CHASE_PLAYERS = 1 };

/* The backdrops: the ground, the costume of the monkeys. The last one has no models. */
enum { BACKDROP_PATTERN = 5, BACKDROPS = 6 };

enum { TITLE_PLAYERS = 2, TITLE_APES = 5, TITLE_TILES = 24 };

struct TitlePictures : UiAnimator {
    ~TitlePictures();
};

/* The pointer for the options; the menus have theirs in the grid. */
struct TitlePointer : Pointer {
    TitlePointer();
    ~TitlePointer();
};

struct TitleGrid : MenuGrid {
    ~TitleGrid();
};

/* sizeof is 0xB50. */
struct Title : MenuTaskList {
    TitlePictures pictures;         /* 0x238 */
    Vec4 cameraPlace;               /* 0x740 */
    Vec4 cameraTarget;              /* 0x750 */
    s32 music;                      /* 0x760: number of the stream that plays "thema30s" */
    u8 canPlayOn;                   /* 0x764: a game was begun or loaded since the console was switched on */
    TitleGrid continueMenu;         /* 0x770 */
    TitleGrid survivalMenu;         /* 0x830 */
    TextHandle survivalText;        /* 0x8F0: the question of the survival menu */
    Archive *backdrop;              /* 0x8F4: the open archive with the models of the ground */
    TextInput *textInput;           /* 0x8F8: exists while a name or a password is typed in */
    OptionsMenu *options;               /* 0x8FC: exists while the options are open, as does their pointer */
    TitlePointer *optionsPointer;   /* 0x900 */
    bool isLoaded;                  /* 0x904: the memory card menu has loaded a game */
    MemoryCardMenu *memoryCard;     /* 0x908 */
    s32 result;                     /* 0x90C: TitleResult; the small menus also put here whether an entry was accepted */
    s32 chase;                      /* 0x910: TitleChase, by chance */
    s32 stage;                      /* 0x914: which backdrop; each demo is followed by another one */
    s32 nets[TITLE_PLAYERS];        /* 0x918: the net of the boy and the club of the girl, objects of the scene */
    Puppet *players[TITLE_PLAYERS]; /* 0x920 */
    Vec4 playerPlaces[TITLE_PLAYERS];   /* 0x930 */
    f32 playerAngles[TITLE_PLAYERS];    /* 0x950 */
    Puppet *apes[TITLE_APES];       /* 0x958 */
    Vec4 apePlaces[TITLE_APES];     /* 0x970 */
    f32 apeAngles[TITLE_APES];      /* 0x9C0 */
    s32 ground[TITLE_TILES];        /* 0x9D4: squares of 512, all around an empty one in the middle */
    EffectHandle lamps[TITLE_APES]; /* 0xA34: the light on the head of each monkey */
    f32 opacity;                    /* 0xA48: of what fades at the moment, 0 to 1 */
    f32 fadeSeconds;                /* 0xA4C: length of the fade, below 0 when it fades out */
    bool isFading;                  /* 0xA50 */
    UiSprite *pattern;              /* 0xA54: the picture of the task "BackGround" */
    f32 logoRise;                   /* 0xA58: moves the logo up by so many 0.8 of the screen; always 1 */
    f32 logoOpacity;                /* 0xA5C: the logo goes when the title menu closes, and comes back with it */
    bool logoIsDone;                /* 0xA60: its animation has ended, or the player pressed START before that */
    UiSprite *shade;                /* 0xA64: "ui_title_bg", black over the scene while the title menu is closed for something
                                     * that opened from it: the smaller menus, the options, a text input, the memory card */
    f32 shadeStrength;              /* 0xA68: 128 is 1.0 */
    f32 idleSeconds, idleLimit;     /* 0xA6C: without input for 30 seconds the title ends with a demo */
    f32 cameraTurn;                 /* 0xA74: radians; one round takes 30 seconds */
    f32 cameraDistance;             /* 0xA78 */
    Vec4 cameraLook;                /* 0xA80: more angles around x and y, changed with the sticks */
    TitleGrid mainMenu;             /* 0xA90 */

    virtual ~Title();               /* the constructor is Title_construct */
    void reset();

    /* matching device: these methods set the order in which addresses of elements are formed. */
    Puppet *&apeAt(s32 i) { return apes[i]; }
    s32 &groundAt(s32 i) { return ground[i]; }
    /* Turns cameraLook around an axis and keeps the angle between -180 and 180 degrees. */
    void turnLook(s32 axis, f32 by);

    void run(MenuTask *task) asm("Title_run");
    void runLogo(MenuTask *task) asm("Title_runLogo");
    void runCamera(MenuTask *task) asm("Title_runCamera");
    void runBackGround(MenuTask *task) asm("Title_runBackGround");
    void runModeSelect(MenuTask *task) asm("Title_runModeSelect");
    void runContinueSelect(MenuTask *task) asm("Title_runContinueSelect");
    void runSurvivalSelect(MenuTask *task) asm("Title_runSurvivalSelect");
};
typedef void (Title::*TitleMethod)(MenuTask *);

/* The steps of the task "GameTitle". */
enum TitleStep {
    TITLE_CREATE = 0,               /* makes everything */
    TITLE_LIGHT_LAMPS = 1,          /* one lamp in each frame */
    TITLE_WAIT_LOGO = 2,            /* START skips it and the next three */
    TITLE_START_SHOW = 3,
    TITLE_START_FADE_IN = 4,
    TITLE_WAIT_START = 5,
    TITLE_START_PRESSED = 6,
    TITLE_START_FADE_OUT = 7,
    TITLE_MENU_OPEN = 8,
    TITLE_MENU_WAIT = 9,            /* the task "ModeSelect" runs */
    TITLE_NAME_OPEN = 10,           /* the name for a new game */
    TITLE_NAME_WAIT = 11,
    TITLE_CONTINUE_OPEN = 12,
    TITLE_CONTINUE_WAIT = 13,       /* the task "ContinueSelect" runs */
    TITLE_OPTIONS_OPEN = 14,
    TITLE_OPTIONS_WAIT = 15,
    TITLE_SURVIVAL_OPEN = 16,
    TITLE_SURVIVAL_WAIT = 17,       /* the task "SurvivalSelect" runs */
    TITLE_SURVIVAL_NAME_OPEN = 18,
    TITLE_SURVIVAL_NAME_WAIT = 19,
    TITLE_CARD_OPEN = 20,           /* loading from the memory card */
    TITLE_CARD_WAIT = 21,
    TITLE_PASSWORD_OPEN = 22,       /* L1, L2, R1, R2 and START in the title menu */
    TITLE_PASSWORD_WAIT = 23,
    TITLE_LIGHT_SCREEN = 24,        /* called as subroutines: the picture comes back or gets dark */
    TITLE_DARKEN_SCREEN = 25,
    TITLE_WAIT_SCREEN = 26,
    TITLE_END = 27                  /* frees the menus and deletes all tasks */
};

extern "C" {
void Title_construct(Title *self);
}

#endif
