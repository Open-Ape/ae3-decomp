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

extern void Layout_visitPictures(Group *);
extern int SoundStream_open(char *);
extern s32 SoundStream_play(u32);
extern s32 SoundStream_setVolume(u32, s32);
extern s32 SoundStream_setLoop(u32, s32);
extern f32 SoundConfig_scaleMgsMusicStream(s32, f32);
extern s32 D_006981A8;
extern void mgsTitleMenu_findBorderTracks(Group *, void *);
extern void mgsTitleMenu_findCursorTracks(Group *, void *);
extern void mgsTitleMenu_findLineTracks(Group *, void *);
extern void mgsTitleMenu_findDifficultyTracks(Group *, void *);
extern void mgsTitleMenu_findAnswerTracks(Group *, void *);
extern char D_006FD7B0[];
extern char D_006FD7C8[];
extern char D_006FD7D8[];
extern char D_006FD7E8[];
extern char D_006FD7F8[];
extern char D_006FD808[];
extern char D_006FD818[];
extern char D_006FD828[];
extern char D_006FD838[];

/* Loads the six layouts of the title menu, sets it to its first step and starts its music; returns -1 if a layout is
 * missing. */
s32 mgsTitleMenu_initialize(u8 *self) {
    Group *p;
    void *r;

    p = create();
    *(Group **)(self + 0x1B8) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FD7C8, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x21);
    Layout_clearFlags(p, 4);

    p = create();
    *(Group **)(self + 0x1B4) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FD7E8, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsTitleMenu_findBorderTracks(p, self + 0x20);

    p = create();
    *(Group **)(self + 0x1C0) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FD7F8, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsTitleMenu_findCursorTracks(p, self + 0xC0);

    p = create();
    *(Group **)(self + 0x1BC) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FD808, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsTitleMenu_findLineTracks(p, self + 0x50);

    p = create();
    *(Group **)(self + 0x1C4) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FD818, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x1B);
    Layout_clearFlags(p, 4);
    mgsTitleMenu_findDifficultyTracks(p, self + 0x110);

    p = create();
    *(Group **)(self + 0x1C8) = p;
    if (!p) return -1;
    r = LayoutFinder_find(manager(), D_006FD828, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    Layout_setFile(p, r);
    Layout_createSprites(p, 0x17);
    Layout_visitPictures(p);
    Layout_clearFlags(p, 4);
    mgsTitleMenu_findAnswerTracks(p, self + 0x150);
    *(int *)(self + 0x1D4) = 0;
    *(s16 *)(self + 0x1CC) = 0;
    *(int *)(self + 0x1D0) = 0;
    {
        int *id = (int *)(self + 0x1DC);
        *id = SoundStream_open(D_006FD838);
        if (*id != -1) {
            SoundStream_play(*id);
            SoundStream_setVolume(*id, (s32)(SoundConfig_scaleMgsMusicStream(D_006981A8, 1.0f) * 100.0f));
        }
        SoundStream_setLoop(*id, 1);
    }
    return 0;
}
