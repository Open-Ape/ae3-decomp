#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
    s32 fC;
} Sg2Sub;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    Sg2Sub sub;
    s32 rest[3];
} Sg2Entry;

extern Sg2Entry D_0074F840[];

/* Gives the byte table that a bank uses to convert the velocity of notes, and its count; called when a player is made. */
s32 vab_getVelocityTable(s32 i, void **out) {
    Sg2Entry *e = &D_0074F840[i];
    Sg2Sub *p = &e->sub;
    *out = p->f8;
    return p->fC;
}
