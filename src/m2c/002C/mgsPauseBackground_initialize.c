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

extern s32 Layout_findPictureOrFirst(Group *, char *);
extern char D_006FBD20[];
extern char D_006FBD30[];
extern char D_006FBD40[];
extern char D_006FBD50[];
extern char D_006FBD60[];
extern char D_006FBD70[];

/* Loads the three background pictures of the pause menu of Mesal Gear Solid; returns -1 if one is missing. */
s32 mgsPauseBackground_initialize(u8 *self) {
    Group *p;
    void *r;

    p = create();
    *(Group **)(self + 0x34) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FBD30, D_006FBD20, D_006FBD40);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x21);
    Layout_clearFlags(p, 4);

    p = create();
    *(Group **)(self + 0x38) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FBD50, D_006FBD20, D_006FBD40);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x21);
    Layout_clearFlags(p, 4);

    p = create();
    *(Group **)(self + 0x3C) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FBD60, D_006FBD20, D_006FBD40);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x21);
    Layout_clearFlags(p, 4);
    *(s32 *)(self + 0x20) = Layout_findPictureOrFirst(p, D_006FBD70);
    *(s32 *)(self + 0x40) = -1;
    *(s32 *)(self + 0x44) = 0;
    return 0;
}
