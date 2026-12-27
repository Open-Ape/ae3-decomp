#ifndef GAME_SYSTEM_REGION_H
#define GAME_SYSTEM_REGION_H

#include "common.h"

/*
 * What makes the versions of the game different: television system, language, and where the program was started from.
 * All of it is set at the very beginning of main and only read afterwards, except the language: the European version asks for it
 * before the title.
 */

/* game_buildKind. The finished game has 2, so none of the developers' functions work. */
enum BuildKind {
    BUILD_DEVELOPMENT = 0,      /* debug menus, debug buttons and capturing of pictures work */
    BUILD_TEST = 1,             /* never set; for some places it is enough that the number is not 2 */
    BUILD_FINAL = 2
};

/* game_startSource: the device in front of the program's own path. */
enum StartSource {
    START_FROM_DEBUGGER = 0,    /* any other path; the messages of the start call it "dsnet" */
    START_FROM_DISC = 1,        /* "cdrom0:" */
    START_FROM_LOADER = 2       /* "atfile:", the messages call it "elfloader" */
};

/* game_consoleLink: whether commands of the developers' computer can arrive. 0 until the second processor is started. */
enum ConsoleLink {
    CONSOLE_LINKED = 2,         /* the remote console makes a receiver; nothing in the game sets this */
    CONSOLE_NOT_LINKED = 3
};

/* game_dataSource: where the files of the game are. The finished game has 3. */
enum DataSource {
    DATA_FROM_NETWORK = 1,      /* a path on the server of the developers */
    DATA_FROM_CD = 2,           /* the archive on the disc */
    DATA_FROM_DVD = 3,
    DATA_FROM_HOST_WITH_CD = 4, /* the developers' computer, with the disc set up as well */
    DATA_FROM_HOST_WITH_DVD = 5
};

/* game_tvSystem */
enum TvSystem {
    TV_NTSC = 0,                /* 59.94 pictures a second */
    TV_PAL = 1                  /* 50 pictures a second, 512 lines */
};

/* language_current, also the index into language_codes. The demo discs ("jp2", "us2" ...) have numbers of their own. */
enum Language {
    LANGUAGE_JP = 0,
    LANGUAGE_JP_DEMO = 1,
    LANGUAGE_US = 2,
    LANGUAGE_US_DEMO = 3,
    LANGUAGE_UK = 4,
    LANGUAGE_GERMAN = 5,
    LANGUAGE_SPANISH = 6,
    LANGUAGE_FRENCH = 7,
    LANGUAGE_ITALIAN = 8,
    LANGUAGE_UK_DEMO = 9,
    LANGUAGE_GERMAN_DEMO = 10,
    LANGUAGE_SPANISH_DEMO = 11,
    LANGUAGE_FRENCH_DEMO = 12,
    LANGUAGE_ITALIAN_DEMO = 13,
    LANGUAGE_KOREAN = 14
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 game_buildKind;
extern s32 game_startSource;
extern s32 game_consoleLink;
extern s32 game_dataSource;
extern s32 game_tvSystem;
extern f32 game_pictureRate;            /* pictures per second: 59.94 or 50 */
extern f32 game_pictureTime;            /* seconds per picture: what most timers of the game add in each step */
extern const char *language_codes[];    /* "jp", "jp2", "us", ... */
extern s32 language_current;
extern u8 language_isEuropean;          /* one of the numbers 4 to 13; the Japanese version does not have it */

/* Where a program with this path was started from (StartSource). Only game_setVersion asks. */
s32 game_startSourceOf(const char *programPath);

/* Sets everything above except the language. The first call of main. */
#ifdef VERSION_SCPS_15096
void game_setVersion(const char *programPath);
#else
void game_setVersion(s32 argc, char **argv);
#endif

/* No commands from outside. Called when the second processor is started. */
void game_setNoConsoleLink(void);

/* The language with which this version starts: Japanese, American or British. Called by main. */
void language_setDefault(void);

/* Changes the language (Language); the caller has to load the texts again. */
void language_set(s32 language);

/* The short name of the language, "us" for example. It is a part of many paths and names of files. */
const char *language_getCode(void);

#ifdef __cplusplus
}
#endif

#endif
