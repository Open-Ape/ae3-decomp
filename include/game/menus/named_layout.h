#ifndef GAME_MENUS_NAMED_LAYOUT_H
#define GAME_MENUS_NAMED_LAYOUT_H

/*
 * NamedLayout: a group of pictures (UiLayout) with a time of its own, whose parts are called by their names. The functions are
 * in src/game/menus/gadget_buttons.cpp; the memory card, the monkey book and other menus use them.
 */
#include "game/menus/parts.h"

/* sizeof is 0x60. */
struct NamedLayout : UiLayout {
    bool isLoaded;                  /* 0x1C: while it is false, all functions do nothing */
    s32 isPlaying;                  /* 0x20: 1 while the time runs */
    bool isShown;                   /* 0x24 */
    bool loops;                     /* 0x25 */
    f32 time;                       /* 0x28: frames */
    f32 speed;                      /* 0x2C: frames of the animation for each frame of the game */
    f32 end;                        /* 0x30 */
    f32 loopStart, loopEnd;         /* 0x34 */
    u64 hiddenParts;                /* 0x40: a bit for each part */
    u64 stillParts;                 /* 0x48: a bit for each part that the animation leaves out */
    u64 stillTracks;                /* 0x50: LayoutTrack: this is not animated */
    u64 trackByPart;                /* 0x58: LayoutTrack: this is animated part by part, so that stillParts counts */
};

/* What an animation of a layout changes. */
enum LayoutTrack {
    TRACK_PLACE = 1,
    TRACK_OPACITY = 2,
    TRACK_PICTURE = 4,              /* the part of the texture */
    TRACK_SCALE = 8
};

/*
 * "part" is the name of a part. Where the function ends with Like, it stands for all parts whose names begin with it; the
 * others stop at the first one that begins with it, except hidePart, showPart, holdPart and releasePart, which want the whole name.
 */
extern "C" {
void NamedLayout_load(NamedLayout *, const char *folder, const char *name, s32 layer);
void NamedLayout_free(NamedLayout *);
void NamedLayout_hidePart(NamedLayout *, const char *part);
void NamedLayout_showPart(NamedLayout *, const char *part);
void NamedLayout_hidePartsLike(NamedLayout *, const char *part);
void NamedLayout_showPartsLike(NamedLayout *, const char *part);
/* A part is left out of the animation, or takes part in it again. Only for the tracks in trackByPart. */
void NamedLayout_holdPart(NamedLayout *, const char *part);
void NamedLayout_releasePart(NamedLayout *, const char *part);
void NamedLayout_holdPartsLike(NamedLayout *, const char *part);
void NamedLayout_releasePartsLike(NamedLayout *, const char *part);
/* The picture that the part shows at a time of its animation. The pictures of digits follow each other: the time is the digit. */
void NamedLayout_setPicture(NamedLayout *, const char *part, f32 time);
void NamedLayout_setPicturesLike(NamedLayout *, const char *part, f32 time);
void NamedLayout_setScaleTime(NamedLayout *, const char *part, f32 time);
void NamedLayout_setOpacityTimesLike(NamedLayout *, const char *part, f32 time);
void NamedLayout_setScaleCenter(NamedLayout *, const char *part, f32 x, f32 y);   /* parts of the picture */
void NamedLayout_setScale(NamedLayout *, const char *part, f32 x, f32 y);
void NamedLayout_setColor(NamedLayout *, const char *part, f32 r, f32 g, f32 b);  /* 0 to 1 */
void NamedLayout_setColorsLike(NamedLayout *, const char *part, f32 r, f32 g, f32 b);
void NamedLayout_movePart(NamedLayout *, const char *part, f32 x, f32 y);         /* away from its place in the layout */
s128 NamedLayout_getCorner(NamedLayout *, const char *part, s32 corner);          /* a place on the screen; 4 is the middle */
void NamedLayout_setTextureRect(NamedLayout *, const char *part, f32 u0, f32 v0, f32 u1, f32 v1);
void NamedLayout_draw(NamedLayout *);                                             /* every frame */
void NamedLayout_advance(NamedLayout *);                                          /* every frame */
void NamedLayout_visitParts(NamedLayout *);  /* goes through the parts and does nothing; called after load */
s32 NamedLayout_hasEnded(NamedLayout *);
}

#endif
