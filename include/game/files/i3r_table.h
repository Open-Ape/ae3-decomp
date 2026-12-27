#ifndef GAME_FILES_I3R_TABLE_H
#define GAME_FILES_I3R_TABLE_H

#include "game/types.h"

/*
 * The loaded I3R files, by name. An I3R file is what the scene draws: the objects of the scene take their data from here. The
 * archives (".pck", Package_addResources), the stream demos (motStream_readRecords) and the sets in chunk files (Archive_addResources) enter their
 * I3R files when they are loaded, and take them out again before the memory is freed.
 *
 * One name can have up to three files for different distances, the usual way to draw far objects with less detail. Each file
 * has a range of distances, "start" to "end" in the archive; without them it is 0 to 10000. An entry also has a priority
 * ("prio", 1000 if the archive says nothing) and a list of properties, pairs of names such as "auto_animation" or "fog" with
 * their value as text.
 *
 * There is room for 512 entries with three files each; nothing checks this.
 *
 * An entry is found by its name. The number that find and add return is quicker and stays the same until the entry is removed.
 */
typedef struct I3rTable {
    struct I3rTableState *state;
#ifdef __cplusplus
    I3rTable();
#endif
} I3rTable;

#ifdef __cplusplus
extern "C" {

/* The table of the game; made at the first call. */
I3rTable *i3rTable();

/* Enters a file for the distances from start to end, in a new entry or in the one with this name, and returns the number of
 * the entry. Ignored if start is 0 and the entry has a file from 0 already. */
s32 I3rTable_add(I3rTable *self, const simd::Octaword &name, void *data, f32 start, f32 end);
/* The number of the entry, or -1. */
s32 I3rTable_find(I3rTable *self, const simd::Octaword &name);
void I3rTable_removeEntry(I3rTable *self, s32 entry);
/* Removes the entry with this name if its first file is `data`; data = 0: in any case. */
void I3rTable_remove(I3rTable *self, const simd::Octaword &name, void *data);

/* The files of an entry, from the nearest range to the furthest. */
void *I3rTable_getData(I3rTable *self, s32 entry, s32 level);
/* The same by name; there must be such an entry. */
void *I3rTable_findData(I3rTable *self, const simd::Octaword &name, s32 level);
s32 I3rTable_getLevelCount(I3rTable *self, u32 entry);
void I3rTable_getRange(I3rTable *self, s32 entry, s32 level, f32 *start, f32 *end);

s32 I3rTable_getPriority(I3rTable *self, u32 entry);
void I3rTable_setPriority(I3rTable *self, s32 entry, s32 priority);

/* Writes the names of all entries, at most max, and returns how many. Nothing in the game calls it. */
s32 I3rTable_getNames(I3rTable *self, simd::Octaword *names, s32 max);

void I3rTable_addProperty(I3rTable *self, s32 entry, const simd::Octaword &name, const simd::Octaword &value);
/* Whether the entry has the property; then its value is stored. */
s32 I3rTable_getProperty(I3rTable *self, s32 entry, const simd::Octaword &name, simd::Octaword *value);

}
#endif

#endif
