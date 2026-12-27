#ifndef GAME_MODELS_PLACEHOLDERS_H
#define GAME_MODELS_PLACEHOLDERS_H

/*
 * The named places of a stage. The data of each stage has a part "placeholder": a list of points with a position, a
 * rotation, a scale and some lines of text. Cameras, bosses, scripts and the player's start look a point up by its name;
 * the enemies of a stage are such points too, whose first line is the type of the enemy.
 *
 * stage_load makes the table (stagePlaceholders) before it creates the objects of the stage, and removes it with the stage.
 */

#include "game/types.h"

struct Matrix;

typedef struct Placeholder {
    SimdOctaword name;
    SimdVector position;      /* 0x20 */
    SimdVector rotation;      /* 0x30: a quaternion */
    SimdVector scale;         /* 0x40: w is 0 */
    s32 unknown_50;             /* a number from the file; no user known */
    s32 optionCount;            /* 0x54 */
    s32 linkLine;               /* 0x58: which line, counted from 1, is the name of another placeholder; 0: none has it */
    /* 0x5C: texts of up to 31 letters. First the options: for an enemy its type ("zako_...") and then one command in each
     * line. If linkLine is not 0, one more line follows them. */
    SimdOctaword *lines;
#ifdef __cplusplus
    ~Placeholder() { delete[] lines; }
#endif
} Placeholder;

/* sizeof is 0x60. */

#ifdef __cplusplus

/* A function object for PlaceholderTable_visit: visit is called once for each place, in no useful order. */
struct PlaceholderVisitor {
    virtual void visit(Placeholder *place) = 0;
};

struct PlaceholderStore;

struct PlaceholderTable {
    PlaceholderStore *store;
};

extern "C" {
extern PlaceholderTable *stagePlaceholders;     /* the table of the current stage */

/* The place with this name, or 0. "_origin" is always there: position, rotation and scale are 0. */
Placeholder *PlaceholderTable_find(PlaceholderTable *self, const simd::Octaword &name);
void PlaceholderTable_visit(PlaceholderTable *self, PlaceholderVisitor *visitor);

/* The name of the place to which this one is linked (the next one of a chain); an empty name without a link. */
simd::Octaword *Placeholder_getLink(Placeholder *self);
/* Rotation, scale and position in one matrix. */
Matrix *Placeholder_getMatrix(Matrix *out, Placeholder *self);

/* file: the part "placeholder" of the data of the stage. Its content is copied. */
void PlaceholderTable_construct(PlaceholderTable *self, const void *file);
void PlaceholderTable_destruct(PlaceholderTable *self);
}

#endif

#endif
