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

extern _Bool spriteLayers_create(s32, s32, s32);
extern void mgsStatus_findWeaponTracks(Group *, void *);
extern void mgsStatus_findHealthTracks(Group *, void *);
extern void mgsStatus_findAlertTracks(Group *, void *);
extern char D_006F9FF0[];
extern char D_006FA000[];
extern char D_006FA010[];
extern char D_006FA020[];
extern char D_006FA028[];
extern char D_006FA038[];

/* Makes the sprite layer and the four layouts of the status display and looks up their pictures; returns -1 if one of
 * them is missing. */
s32 mgsStatus_loadLayouts(u8 *self) {
    Group *p;
    void *r;

    *(s32 *)(self + 0x298) = 0;
    spriteLayers_create(4, 0x10, 0x20);

    p = create();
    *(Group **)(self + 0x2A0) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FA000, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 4);
    Layout_clearFlags(p, 4);
    mgsStatus_findWeaponTracks(p, self + 0xB4);

    p = create();
    *(Group **)(self + 0x2A8) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FA020, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 4);
    Layout_clearFlags(p, 4);
    mgsStatus_findHealthTracks(p, self + 0x238);

    p = create();
    *(Group **)(self + 0x2B0) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FA028, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 4);
    Layout_clearFlags(p, 4);
    mgsStatus_findAlertTracks(p, self + 0x20);

    p = create();
    *(Group **)(self + 0x2AC) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FA038, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 4);
    Layout_clearFlags(p, 4);
    *(s32 *)(self + 0x2A4) = 0;
    return 0;
}
