#include "common.h"

typedef struct {
    void *resource;
    int f4, f8, fC, f10, f14, f18;
} Group;

extern void *_Znwj(unsigned int);
extern void *boss_cutinLoader __attribute__((weak));
extern void *LayoutFinder_find(void *, char *, char *, char *);
extern void Layout_setFile(Group *, void *);
extern void Layout_createSprites(Group *, int);
extern void Layout_clearFlags(Group *, int);
static inline Group *create(void) {
    Group *p = _Znwj(sizeof(Group));
    p->resource = 0;
    p->f8 = 0;
    p->f4 = 0;
    p->fC = 0;
    p->f10 = 0;
    p->f14 = 0;
    return p;
}

static inline void *manager(void) {
    if (!boss_cutinLoader)
        boss_cutinLoader = _Znwj(1);
    return boss_cutinLoader;
}

extern void mgsHintScreen_findBorderTracks(Group *, void *);
extern void mgsHintScreen_findCursorTracks(Group *, void *);
extern void mgsHintScreen_findListTracks(Group *, void *);
extern void mgsHintScreen_findControlsTracks(Group *, void *);
extern char D_006F9D90[];
extern char D_006F9DA0[];
extern char D_006F9DB0[];
extern char D_006F9DC0[];
extern char D_006F9DD0[];
typedef struct { char *file; char *dir; } Source;
extern char D_006F9D28[], D_006F9D40[], D_006F9D50[], D_006F9D58[], D_006F9D68[];

/* Sets the start values and loads the five layouts from the archive of the title or of the game; returns -1 if one is
 * missing. */
s32 mgsHintScreen_initialize(u8 *self, s32 kind) {
    Source sources[3] = { { D_006F9D28, D_006F9D40 }, { D_006F9D50, D_006F9D50 }, { D_006F9D58, D_006F9D68 } };
    Group *p;
    void *r;

    *(Group * *)(self + 0x184) = 0;
    *(Group * *)(self + 0x18C) = 0;
    *(s16 *)(self + 0x198) = -1;
    *(Group * *)(self + 0x190) = 0;
    *(Group * *)(self + 0x188) = 0;
    *(Group * *)(self + 0x194) = 0;
    *(void * *)(self + 0x1A0) = 0;
    *(s32 *)(self + 0x1A8) = kind;
    *(void * *)(self + 0x19C) = 0;
    if (kind == 1) return 0;

    p = create();
    *(Group **)(self + 0x184) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006F9D90, sources[kind].file, sources[kind].dir);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsHintScreen_findBorderTracks(p, self + 0x20);

    p = create();
    *(Group **)(self + 0x188) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006F9DA0, sources[kind].file, sources[kind].dir);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x21);
    Layout_clearFlags(p, 4);

    p = create();
    *(Group **)(self + 0x190) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006F9DB0, sources[kind].file, sources[kind].dir);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsHintScreen_findCursorTracks(p, self + 0xF0);

    p = create();
    *(Group **)(self + 0x18C) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006F9DC0, sources[kind].file, sources[kind].dir);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsHintScreen_findListTracks(p, self + 0x50);

    p = create();
    *(Group **)(self + 0x194) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006F9DD0, sources[kind].file, sources[kind].dir);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsHintScreen_findControlsTracks(p, self + 0x150);
    return 0;
}
