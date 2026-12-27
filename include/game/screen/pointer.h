#ifndef GAME_SCREEN_POINTER_H
#define GAME_SCREEN_POINTER_H

#include "game/types.h"

/*
 * The pointer of the menus, and the two answers yes and no with a pointer of their own. Both are layouts of pictures
 * (struct Layout in window.h) that the menu updates and draws in every frame.
 *
 * All places are parts of the screen: 0, 0 is the upper left corner and 1, 1 the lower right one.
 *
 * Movements and fades have a speed, not a time: in every frame the value goes a share of the way that is left to its goal:
 * 0.2 is a soft movement, 1 arrives with the next update, and 0 sets the value at once.
 */

struct Layout;

/* The pointer that slides to the chosen entry of a menu. It is a layout with a motion that runs once. */
struct MenuPointer {
    Layout *layout;         /* 0x00: null until MenuPointer_load */
    u8 isShown;             /* 0x04: true or false */
    f32 frame;              /* 0x08: of the motion of the pictures, in 60ths of a second */
    f32 lastFrame;          /* 0x0C: the motion stays there */
    f32 moveSpeed;          /* 0x10: part of the way that is left, for each frame */
    simd::Vector place;     /* 0x20 */
    simd::Vector goal;      /* 0x30: where it goes; x and y are used, z is 0 */
    f32 opacity;            /* 0x40: 0 invisible, 1 opaque */
    f32 opacityGoal;        /* 0x44 */
    f32 fadeSpeed;          /* 0x48: as moveSpeed, for the opacity */
    /* A third value of this kind. Only MenuPointer_setUnused writes it, and nothing reads it. */
    f32 unusedSpeed;        /* 0x4C */
    f32 unusedValue;        /* 0x50 */
    f32 unusedGoal;         /* 0x54 */

    MenuPointer();
    ~MenuPointer();
};

/* sizeof is 0x60. */

/* The answers, as index of their pictures. Yes is on the left: menus send the pointer to it with the left button. */
enum YesNoAnswer {
    ANSWER_YES = 0,
    ANSWER_NO = 1
};

/*
 * The pictures of the words yes and no, with a pointer at the chosen one. The question itself is a text of the menu. This
 * class does not read the controller: the menu does, and calls YesNoAnswers_choose.
 */
struct YesNoAnswers {
    MenuPointer *pointer;   /* 0x00 */
    Layout *layout;         /* 0x04 */
    s32 chosen;             /* 0x08: YesNoAnswer */
    f32 opacity;            /* 0x0C: of the chosen picture and the pointer; the other picture has half of it */
    s32 pictures[2];        /* 0x10: number of the picture in the layout, for each YesNoAnswer */
    simd::Vector offset;    /* 0x20: added to the places in the file */

    YesNoAnswers();
    ~YesNoAnswers();
};

/* sizeof is 0x30. */

extern "C" {

/* The constructors and destructors under names that C has as well. The compiler makes two copies of each; those with _base
 * have no caller. The destructors unload what is loaded. */
void MenuPointer_construct_base(MenuPointer *self);
void MenuPointer_construct(MenuPointer *self);
void MenuPointer_destruct_base(MenuPointer *self);
void MenuPointer_destruct(MenuPointer *self);
/* Makes the pictures in a layer of sprites, from the layout "ui_pointer" in a file of an archive. That is "ui_static" in
 * "/static" for all menus but the choice of the language, which brings a file of its own: "ui" in "/etc/langselect". The
 * Japanese version has no such choice, and no parameters for the file. The pointer is invisible at first: it needs
 * MenuPointer_show, MenuPointer_fadeTo and MenuPointer_moveTo. */
#ifdef VERSION_SCPS_15096
void MenuPointer_load(MenuPointer *self, s32 layer);
#else
void MenuPointer_load(MenuPointer *self, s32 layer, const char *archive, const char *file);
#endif
void MenuPointer_unload(MenuPointer *self);
void MenuPointer_show(MenuPointer *self, s32 shown);
/* Where it goes from now on; speed is the part of the way that is left, for each frame. 0: it is there at once. */
void MenuPointer_moveTo(MenuPointer *self, f32 x, f32 y, f32 speed);
/* The same as MenuPointer_fadeTo for a value that nothing reads. No caller. */
void MenuPointer_setUnused(MenuPointer *self, f32 value, f32 speed);
/* The opacity it gets from now on, 0 to 1. */
void MenuPointer_fadeTo(MenuPointer *self, f32 opacity, f32 speed);
/* Moves it on by one frame. */
void MenuPointer_update(MenuPointer *self);
/* Shows it in this frame. */
void MenuPointer_draw(MenuPointer *self);

void YesNoAnswers_construct_base(YesNoAnswers *self);
void YesNoAnswers_construct(YesNoAnswers *self);
void YesNoAnswers_destruct_base(YesNoAnswers *self);
void YesNoAnswers_destruct(YesNoAnswers *self);
/* Makes the pictures and the pointer in a layer of sprites, from the layout "ui_yesno". no: the pointer begins at no.
 * atFilePlace: the pictures stand where the file has them, not 0.1 lower. Every caller passes false, and then sets an offset
 * of its own and chooses an answer, so the place that this function gives is never seen. */
void YesNoAnswers_load(YesNoAnswers *self, s32 layer, u8 no, u8 atFilePlace);
void YesNoAnswers_unload(YesNoAnswers *self);
/* Moves the pictures away from their places in the file. The pointer follows with the next YesNoAnswers_choose. */
void YesNoAnswers_setOffset(YesNoAnswers *self, u128 offset);
/* Chooses a YesNoAnswer and sends the pointer there; speed as in MenuPointer_moveTo. */
void YesNoAnswers_choose(YesNoAnswers *self, s32 answer, f32 speed);
void YesNoAnswers_setOpacity(YesNoAnswers *self, f32 opacity);
s32 YesNoAnswers_isYes(YesNoAnswers *self);
/* Moves the pointer on by one frame. */
void YesNoAnswers_update(YesNoAnswers *self);
/* Shows the pictures and the pointer in this frame. */
void YesNoAnswers_draw(YesNoAnswers *self);

}

#endif
