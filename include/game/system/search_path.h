#ifndef GAME_SYSTEM_SEARCH_PATH_H
#define GAME_SYSTEM_SEARCH_PATH_H

#include "common.h"

/*
 * Two helpers of the effects: a list of folders in which a file is looked for, and the error messages.
 *
 * The effects have two search paths (effects_library): one for the effect files and one for their textures. When a group of effects is
 * loaded, effects_readTextures sets the one for textures to the folder ".". Only effects_setFolder sets both to a folder that was chosen, with
 * "texture/" and "../_common/texture/" up to four folders higher for the textures; nothing in the finished game
 * calls it, nor effects_loadFile, the only one that looks for an effect file.
 *
 * Usable from C++ only; C sources use the functions below with a pointer to a pointer.
 */

struct SearchPathData;

struct SearchPath {
    SearchPathData *data;       /* 0x00 */

    SearchPath();
    ~SearchPath();
};

extern "C" {

/* A text that SearchPath_getNext puts in front of every folder: "" or the folder of the effects that was chosen. */
void SearchPath_setBase(SearchPath *self, const char *base);

/* Removes all folders. */
void SearchPath_clear(SearchPath *self);

/* Adds a folder at the end, normally with "/" as its last character, because the name of the file is put directly behind it. */
void SearchPath_add(SearchPath *self, const char *folder);

/* SearchPath_getNext begins with the first folder again. */
void SearchPath_rewind(SearchPath *self);

/* The next folder behind the base, or 0 after the last one. The text is valid until the next call, for any search path. */
const char *SearchPath_getNext(SearchPath *self);

/* Remembers an error message, for example "Bad function name. [%s]". At most 1023 characters. */
void effectErrors_add(const char *format, ...);

/* The oldest message, which is then removed; 0 if there is none. Probably for a tool of the developers: the game does not call
 * it, so messages stay in memory. */
const char *effectErrors_takeFirst();

}

#endif
