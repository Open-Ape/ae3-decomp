/*
 * Television system, language and start of this version of the game (see the header). main calls game_setVersion and
 * language_setDefault before anything else.
 */
#include "game/system/region.h"

extern "C" {

extern const char D_006CCA48[];         /* "cdrom0:" */
extern const char D_006CCA50[];         /* "atfile:" */
s32 strlen(const char *text);
s32 strncmp(const char *a, const char *b, s32 length);

s32 game_startSourceOf(const char *programPath)
{
    if (strncmp(programPath, D_006CCA48, strlen(D_006CCA48)) == 0)
        return START_FROM_DISC;
    if (strncmp(programPath, D_006CCA50, strlen(D_006CCA50)) == 0)
        return START_FROM_LOADER;
    return START_FROM_DEBUGGER;
}

#ifdef VERSION_SCPS_15096
void game_setVersion(const char *programPath)
#else
void game_setVersion(s32, char **argv)
#endif
{
    game_buildKind = BUILD_FINAL;
#ifdef VERSION_SCPS_15096
    game_startSource = game_startSourceOf(programPath);
#else
    game_startSource = game_startSourceOf(argv[0]);
#endif
    game_dataSource = DATA_FROM_DVD;
#ifdef VERSION_SCES_53642
    game_tvSystem = TV_PAL;
    game_pictureRate = 50.0f;
    game_pictureTime = 1.0f / 50.0f;
    game_consoleLink = 0;
#else
    game_pictureRate = 59.94f;
    game_pictureTime = 1.0f / 59.94f;
    game_consoleLink = 0;
    game_tvSystem = TV_NTSC;
#endif
}

void game_setNoConsoleLink(void)
{
    game_consoleLink = CONSOLE_NOT_LINKED;
}

void language_setDefault(void)
{
#if defined(VERSION_SCES_53642)
    language_set(LANGUAGE_UK);
#elif defined(VERSION_SCPS_15096)
    language_current = LANGUAGE_JP;
#else
    language_set(LANGUAGE_US);
#endif
}

void language_set(s32 language)
{
    language_current = language;
#ifndef VERSION_SCPS_15096
    language_isEuropean = language >= LANGUAGE_UK && language <= LANGUAGE_ITALIAN_DEMO;
#endif
}

const char *language_getCode(void)
{
    return language_codes[language_current];
}

}
