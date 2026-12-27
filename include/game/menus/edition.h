#ifndef GAME_MENUS_EDITION_H
#define GAME_MENUS_EDITION_H

/* The edition of the game, language_current: the language and whether it is a demo disc. The texts are in language_codes, and the files
 * of each are in a folder with this name. The versions start as 0 (Japan), 2 (America) and 4 (Europe, before the choice). */
enum Edition {
    EDITION_JP = 0, EDITION_JP_DEMO = 1,        /* "jp", "jp2" */
    EDITION_US = 2, EDITION_US_DEMO = 3,        /* "us", "us2" */
    EDITION_UK = 4, EDITION_DE = 5, EDITION_ES = 6, EDITION_FR = 7, EDITION_IT = 8,
    EDITION_UK_DEMO = 9, EDITION_DE_DEMO = 10, EDITION_ES_DEMO = 11, EDITION_FR_DEMO = 12, EDITION_IT_DEMO = 13, /* "uk2" ... */
    EDITION_KR = 14                             /* "kr" */
};

#endif
