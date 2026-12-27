/* Small functions. Most of them were generated and have placeholder types; those with a struct or a version
   switch are written by hand. */
#include "text_letter.h"

/* Empty; belongs to the debug menu of the scroll consoles, where it probably had no work to do. Nobody calls it. */
void scrollConsoleMenu_doNothing(void) {
}

/* Empty; the last function of the debug menu of the scroll consoles, probably for its closing. Nobody calls it. */
void scrollConsoleMenu_doNothingAtEnd(void) {
}

/* Empty function that nothing calls; its purpose is no longer visible. */
void textMemory_unusedEmptyFirst(void) {
}

/* Empty function that nothing calls; its purpose is no longer visible. */
void textMemory_unusedEmptySecond(void) {
}

/* Empty function that nothing calls; its purpose is no longer visible. */
void textMemory_unusedEmptyThird(void) {
}

/* Constructor of the empty object of the text system; copy for derived classes, which nothing calls. */
void TextSystem_construct_base(void) {
}

/* Constructor of the object of the text system, which has no contents of its own. */
void TextSystem_construct(void) {
}

/* Destructor of the empty object of the text system; copy for derived classes, which nothing calls. */
void TextSystem_destruct_base(void) {
}

/* Destructor of the object of the text system; there is nothing to do. */
void TextSystem_destruct(void) {
}

extern unsigned char D_0063F934;
/* Tells whether the small readings above Japanese signs are to be shown. */
unsigned char textSystem_showsReadings(void) {
    return D_0063F934;
}

extern int D_0063F920;
/* Gives the object of the text system; nothing calls it. */
int textSystem_get(void) {
    return D_0063F920;
}

extern int D_0063F930;
/* Gives the cache that keeps the letters ready for drawing. */
int textSystem_getFontCache(void) {
    return D_0063F930;
}

/* Loads the font for a mode; the later versions have nothing left to do here. */
#ifdef VERSION_SCPS_15096
extern char **D_0063F968;
extern unsigned char D_0072BFB4;
extern const char D_006DBD90[], D_006DBDB0[];
void fontFiles_loadMain(const char *);
char **string_assign(char **, char **);

/* Does nothing; called with a number for boy, girl, start or end of the minigame Mesal Gear Solid, probably once to
 * change the font. */
void fontFiles_onPlayModeChosen(int mode) {
    switch (mode) {
    case 0:
        fontFiles_loadMain(D_006DBDB0);
        break;
    case 1:
        fontFiles_loadMain(D_006DBD90);
        break;
    case 2:
        string_assign(&D_0063F968[2], D_0063F968);
        fontFiles_loadMain("mgs_rodin_18x18.apefnt");
        break;
    case 3: {
        char **fonts = D_0063F968;
        char *name = fonts[2];
        name[((int *)name)[-3]] = D_0072BFB4;
        fontFiles_loadMain(fonts[2]);
        break;
    }
    }
}
#else
/* Does nothing; called with a number for boy, girl, start or end of the minigame Mesal Gear Solid, probably once to
 * change the font. */
void fontFiles_onPlayModeChosen(void) {
}
#endif

/* The body is left out of all versions; only the Japanese one still has a trace of it. */
#ifdef VERSION_SCPS_15096
/* Does nothing; called when a font has been loaded and has got its number. */
void Font_onLoaded(void *font) {
    /* matching device: the text buffer of the missing body, which still takes stack space. */
    char text[0x20];
}
#else
/* Does nothing; called when a font has been loaded and has got its number. */
void Font_onLoaded(void) {
}
#endif

/* Does nothing; called when a sign from 0x2000 to 0x30FE is to be drawn, for example punctuation or a Japanese syllable. */
void Font_onSymbolAdded(int entry, int id) {
}

/* The class of the fonts in src/cpp/001E/fonts_load.cpp. */
struct Font {
    char pad[0x1C];
#ifndef VERSION_SCPS_15096
    int f1C; /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    int id;
    char *a;
};

/* Address of the table of pages in a font file, which stands behind the header of 128 bytes. */
char *Font_getPageTable(struct Font *p) {
    return p->a + 128;
}

