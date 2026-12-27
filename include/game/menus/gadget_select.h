#ifndef GAME_MENUS_GADGET_SELECT_H
#define GAME_MENUS_GADGET_SELECT_H

/*
 * What many screens are drawn with: a set of layouts that are found by their names (LayoutSet), each with an animation of
 * its own (AnimatedLayout, Tween), and one pointer that goes from place to place (PointCursor). C++ only.
 *
 * Nothing here is about gadgets alone, although the original file is listed under that name (only the sound for
 * moving the cursor is called "Gaget_System"). The gallery, the choice of a stage, the screen of the travel demo and the
 * display of the car use it.
 *
 * A screen makes a LayoutSet, adds the layouts of a file, and calls update and draw in each frame. It moves a layout by
 * writing into its Tweens. The usual way to start an animation is LayoutSet_play.
 */

#include "game/menus/parts.h"

/* A number that moves to a target, once in each frame. */
struct Tween {
    enum Mode {
        LINEAR = 0,                 /* by step in each frame */
        SMOOTH = 1                  /* by a part of the way that is left */
    };

    f32 value;                      /* 0x00 */
    f32 step;                       /* 0x04: above 0, also for the way down */
    f32 target;                     /* 0x08 */
    s32 mode;                       /* 0x0C */
    f32 rate;                       /* 0x10: for SMOOTH, 0 to 1 */
    bool wraps;                     /* 0x14: LINEAR, upwards: when it gets there it begins again at 0 */
};

/* sizeof is 0x18. */

struct AnimatedLayout;

extern "C" {
void AnimatedLayout_construct(AnimatedLayout *self, const simd::Octaword *name, void *data, s32 layer) throw();
void AnimatedLayout_copy(AnimatedLayout *self, const AnimatedLayout *from) throw();
}

/* A layout with a name and what moves in it. sizeof is 0x90. */
struct AnimatedLayout {
    simd::Octaword name;            /* 0x00 */
    /* what follows the time below */
    bool animatesPlace;             /* 0x20: place and rotation */
    bool animatesOpacity;           /* 0x21 */
    bool animatesScale;             /* 0x22 */
    bool animatesTexture;           /* 0x23: the piece of the texture; false after AnimatedLayout_setPartFrame */
    bool hasOpacity;                /* 0x24: false at first; true: the opacity below counts */
    bool isShown;                   /* 0x25 */
    Tween time;                     /* 0x28: frame of the animation; a negative one counts from the end */
    Tween opacity;                  /* 0x40: 0 to 1 */
    Tween x;                        /* 0x58: moves it on the screen, in parts of the screen */
    Tween y;                        /* 0x70 */
    UiLayout *layout;               /* 0x88 */

    AnimatedLayout(const simd::Octaword *name, void *data, s32 layer) { AnimatedLayout_construct(this, name, data, layer); }
    AnimatedLayout(const AnimatedLayout &from) throw() { AnimatedLayout_copy(this, &from); }
};

/*
 * A pointer with up to 50 places in rows, and the choice of one of them with the controller. The screen looks at the result
 * and clears it to go on. sizeof is 0x210.
 */
struct PointCursor {
    enum { MAX_POINTS = 50 };

    enum Result {
        CHOOSING = 0,
        CANCELLED = 1,              /* TRIANGLE or SQUARE */
        ACCEPTED = 2,               /* CROSS or CIRCLE */
        WITHOUT_INPUT = 3           /* it only shows the pointer at the first place, which the screen moves itself */
    };

    struct Point {
        f32 x, y;
    };

    /* names of sounds; an empty one is not played */
    simd::Octaword moveSound;       /* 0x000 */
    simd::Octaword cancelSound;     /* 0x020 */
    simd::Octaword acceptSound;     /* 0x040 */
    Point points[MAX_POINTS];       /* 0x060: parts of the screen; its middle at first */
    s32 index;                      /* 0x1F0: the chosen place */
    s32 count;                      /* 0x1F4: how many places */
    s32 columns;                    /* 0x1F8: places in a row; 0: one row, up and down do nothing */
    s32 repeat;                     /* 0x1FC: how fast it goes on while a button is held, see MenuKeys_get; 3 at first */
    f32 speed;                      /* 0x200: of the pointer, the part of the way for each frame; 0.2 at first */
    s32 result;                     /* 0x204: Result */
    Pointer *pointer;               /* 0x208: null while the cursor is closed */
};

struct AnimatedLayoutList;          /* a std::list of AnimatedLayout */

struct LayoutSet {
    AnimatedLayoutList *layouts;    /* in the order in which they were added */
    PointCursor *cursor;
};

extern "C" {
void MenuTween_update(Tween *self);

void PointCursor_construct(PointCursor *self);
void PointCursor_destruct(PointCursor *self);
void PointCursor_open(PointCursor *self, s32 count, s32 index);
void PointCursor_openWithoutInput(PointCursor *self);
void PointCursor_close(PointCursor *self);
void PointCursor_update(PointCursor *self);
void PointCursor_draw(PointCursor *self);
void PointCursor_setShown(PointCursor *self, bool isShown);
void PointCursor_clearResult(PointCursor *self);
void PointCursor_setPoint(PointCursor *self, s32 index, f32 x, f32 y);
void PointCursor_setOpacity(PointCursor *self, f32 opacity, f32 speed);
void PointCursor_jumpTo(PointCursor *self, s32 index);

void AnimatedLayout_update(AnimatedLayout *self);
void AnimatedLayout_free(AnimatedLayout *self);
void AnimatedLayout_showPart(AnimatedLayout *self, const char *part, bool isShown);
void AnimatedLayout_show(AnimatedLayout *self, bool isShown);
void AnimatedLayout_setColor(AnimatedLayout *self, f32 red, f32 green, f32 blue);
void AnimatedLayout_setPartFrame(AnimatedLayout *self, const char *part, f32 frame);
void AnimatedLayout_setPriority(AnimatedLayout *self, s32 priority);

void LayoutSet_construct(LayoutSet *self);
void LayoutSet_destruct(LayoutSet *self);
/* data is what a layout file has under a name (PackageSection_getEntry); the layer has the textures. */
AnimatedLayout *LayoutSet_add(LayoutSet *self, const simd::Octaword *name, void *data, s32 layer);
void LayoutSet_remove(LayoutSet *self, const simd::Octaword &name);
void LayoutSet_clear(LayoutSet *self);
/* null if there is none with this name */
AnimatedLayout *LayoutSet_find(LayoutSet *self, const simd::Octaword &name);
AnimatedLayout *LayoutSet_findText(LayoutSet *self, const char *name);
AnimatedLayout *LayoutSet_play(LayoutSet *self, const char *name);
void LayoutSet_show(LayoutSet *self, const char *name, bool isShown);
void LayoutSet_showAll(LayoutSet *self, bool isShown);
void LayoutSet_setOpacity(LayoutSet *self, f32 opacity);
void LayoutSet_update(LayoutSet *self);
void LayoutSet_draw(LayoutSet *self);
}

#endif
