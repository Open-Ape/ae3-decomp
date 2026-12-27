#ifndef GAME_SCREEN_LAYOUT_SET_H
#define GAME_SCREEN_LAYOUT_SET_H

/*
 * LayoutSet: up to 32 animated layouts of a menu, reached by numbers that the menu gives them. A layout is a group of pictures
 * with a motion, read from a file of an archive (see Layout in window.h). A slot of the set plays either a whole layout or one
 * picture out of the layout of another slot, each with a time and a mode of its own.
 *
 * The title, the fortune shop and the menus of Mesal Gear Solid have one as a member: they load the slots when they begin, set
 * modes and times directly, and call GameLayoutSet_update in every frame.
 */

#include "game/screen/window.h"

#ifdef __cplusplus

enum { LAYOUT_SLOT_COUNT = 32 };

/* What the time of a slot does. */
enum LayoutMode {
    LAYOUT_LOOP_BACKWARDS = -2,
    LAYOUT_BACKWARDS = -1,          /* to 0, then LAYOUT_STILL */
    LAYOUT_STILL = 0,               /* shown, but the time stands */
    LAYOUT_ONCE = 1,                /* to the end, then LAYOUT_STILL */
    LAYOUT_LOOP = 2,
    LAYOUT_LEFT_ALONE = 3,          /* the set does nothing with it */
    LAYOUT_HIDDEN = 4
};

/* Which parts of the motion a slot plays, and one more bit. */
enum LayoutTrack {
    TRACK_PLACE = 1,
    TRACK_TEXTURE = 2,              /* the part of the texture that is shown */
    TRACK_SIZE = 4,
    TRACK_OPACITY = 8,
    TRACK_IGNORES_PAUSE = 0x10      /* no track: the time goes on while the set is paused */
};

enum { WHOLE_LAYOUT = -1 };

/* One list for each value, with a place for each slot. */
struct LayoutSlots {
    Layout *layouts[LAYOUT_SLOT_COUNT];     /* 0x000: 0 for a free slot; several slots can share one */
    s32 modes[LAYOUT_SLOT_COUNT];           /* 0x080: LayoutMode */
    s32 tracks[LAYOUT_SLOT_COUNT];          /* 0x100: LayoutTrack; all four from the beginning */
    s32 pictures[LAYOUT_SLOT_COUNT];        /* 0x180: number of the picture, or WHOLE_LAYOUT: the slot owns the layout */
    f32 steps[LAYOUT_SLOT_COUNT];           /* 0x200: frames of the motion for each frame of the game */
    f32 times[LAYOUT_SLOT_COUNT];           /* 0x280: in frames of the motion */
    f32 starts[LAYOUT_SLOT_COUNT];          /* 0x300: where the loops begin and end */
    f32 ends[LAYOUT_SLOT_COUNT];            /* 0x380 */
    f32 offsetX[LAYOUT_SLOT_COUNT];         /* 0x400: away from the place in the file, in pixels */
    f32 offsetY[LAYOUT_SLOT_COUNT];         /* 0x480 */
};

struct LayoutSet {
    LayoutSlots slots;              /* 0x004 */
    s32 paused;                     /* 0x504: not 0: the times stand still */

    LayoutSet();
    virtual ~LayoutSet();
};                                  /* 0x508 */

extern "C" {
/* Loads a layout into a slot: archive folder, file in it ("ui_title") and name of the layout. layer: as for the sprites. */
void GameLayoutSet_load(LayoutSet *self, s32 slot, s32 layer, const char *folder, const char *file, const char *name);
/* The slot plays one picture of the layout that another slot has loaded. */
void GameLayoutSet_takePicture(LayoutSet *self, s32 slot, s32 ownerSlot, const char *picture);
void GameLayoutSet_clear(LayoutSet *self);              /* empties all slots */
void GameLayoutSet_remove(LayoutSet *self, s32 slot);
void GameLayoutSet_update(LayoutSet *self);             /* every frame */

/* For these three a slot with a whole layout takes the picture with this name; 0: the first one, or all of them. */
void *GameLayoutSet_getSprite(LayoutSet *self, s32 slot, const char *picture);
void GameLayoutSet_setOpacity(LayoutSet *self, s32 slot, const char *picture, f32 opacity);         /* 0.0 to 1.0 */
void GameLayoutSet_setColor(LayoutSet *self, s32 slot, const char *picture, f32 red, f32 green, f32 blue);
}

#endif

#endif
