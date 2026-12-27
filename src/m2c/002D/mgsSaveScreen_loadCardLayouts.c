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

extern void mgsSaveScreen_resetCard(void *);
extern void mgsSaveScreen_findCursorTracks(Group *, void *);
extern void mgsSaveScreen_findListTracks(Group *, void *);
extern char D_006FCD28[];
extern char D_006FCD40[];
extern char D_006FCD50[];
extern char D_006FCD60[];
extern char D_006FCD78[];
extern char D_006FCD90[];
extern char D_006FCD98[];

#ifdef VERSION_SCPS_15096
enum {
    FIRST_RESOURCE = 0x614,
    SECOND_RESOURCE = 0x618
};
#else
enum {
    FIRST_RESOURCE = 0x618,
    SECOND_RESOURCE = 0x61C
};
#endif

/* Loads the pictures of the open screen and the two icon files that a save on the memory card needs; returns -1 if a
 * layout is missing. */
s32 mgsSaveScreen_loadCardLayouts(u8 *self) {
    Group *p;
    void *r;

    p = create();
    *(Group **)(self + 0x54C) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FCD40, D_006FCD28, D_006FCD50);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x21);
    Layout_clearFlags(p, 4);

    p = create();
    *(Group **)(self + 0x550) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FCD60, D_006FCD28, D_006FCD50);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsSaveScreen_findCursorTracks(p, self + 0x50);

    p = create();
    *(Group **)(self + 0x554) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FCD78, D_006FCD28, D_006FCD50);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsSaveScreen_findListTracks(p, self + 0xA0);
    r = LayoutFinder_find(manager(), D_006FCD90, D_006FCD28, D_006FCD50);
    *(void **)(self + FIRST_RESOURCE) = r;
    /* Retail stores zero at address zero on this failure path. */
    if (!r) *(s32 *)r = 0;
    r = LayoutFinder_find(manager(), D_006FCD98, D_006FCD28, D_006FCD50);
    *(void **)(self + SECOND_RESOURCE) = r;
    /* Retail stores zero at address zero on this failure path. */
    if (!r) *(s32 *)r = 0;
    mgsSaveScreen_resetCard(self);
    return 0;
}
