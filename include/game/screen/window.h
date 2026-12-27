#ifndef GAME_SCREEN_WINDOW_H
#define GAME_SCREEN_WINDOW_H

#include "game/types.h"
#include "quadword_pair.h"

/*
 * Windows with a text, and two small helpers for menus that stand in the same file:
 *
 *     WindowManager   128 windows, each a frame (a layout of pictures) with one text in it, or the text alone
 *     StepRunner      the steps of a menu: a pointer to the function that is called every frame
 *     LayoutPlayer    plays the motion of a layout once or in a loop
 */

/* What a layout file begins with. */
typedef struct LayoutFile {
    u32 magic;
    u8 pictureCount;
    u8 pad05[3];
    f32 length;             /* 0x08: frames of its motion */
} LayoutFile;

/*
 * A group of pictures on the screen, as a layout file describes it. The functions that work with it are
 * in wipe.h.
 */
typedef struct Layout {
    const LayoutFile *file;
    void *tracks;           /* 0x04 */
    void *slots;            /* 0x08: one for each picture */
    void *unknown_0C;
    void *unknown_10;
    void *unknown_14;
    void *unknown_18;        /* the constructor does not set it */

#ifdef __cplusplus
    Layout()
    {
        file = 0;
        slots = 0;
        tracks = 0;
        unknown_0C = 0;
        unknown_10 = 0;
        unknown_14 = 0;
    }
#endif
} Layout;

/* sizeof is 0x1C. */

/* Bits of the pictures of a layout, for Layout_setFlags and Layout_clearFlags. */
enum PictureFlag {
    PICTURE_LINKED = 1,     /* in the list of its layer */
    PICTURE_SHOWN = 4,      /* drawn in every frame */
    PICTURE_SHOWN_ONCE = 8  /* drawn in this frame only */
};

/* What a window looks like. */
enum WindowKind {
    WINDOW_PLAIN = 0,       /* ui_window: questions with yes and no (YesNoWindowImpl_construct) */
    WINDOW_TYPE_A = 1,      /* wnd_type_a: under the pictures of /etc/secret and on the last screen of the demo */
    WINDOW_UNUSED_2 = 2,    /* gets a layout without a file; nobody opens one */
    WINDOW_TYPE_C = 3,      /* wnd_type_c: the clip viewer, which gives it its edges */
    WINDOW_MESSAGE = 4,     /* textwindow_l from the files of the film studio: help and messages there */
    WINDOW_TEXT_ONLY = 5    /* no frame, only a text: mostly the entries of a menu; also questions that bring no text */
};

/* One window. Places are parts of the screen: 0, 0 is the upper left corner and 1, 1 the lower right one. */
typedef struct Window {
    b8 isOpen;              /* 0x00 */
    s32 kind;               /* 0x04: WindowKind */
    Layout *frame;          /* 0x08: null for WINDOW_TEXT_ONLY */
    s32 text;               /* 0x0C: handle of a TextLabel (text_panel.h) */
    f32 left, top;          /* 0x10: the text is placed from this corner */
    f32 right, bottom;      /* 0x18: only written */
} Window;

/* sizeof is 0x20. */

enum { WINDOW_COUNT = 128 };

/*
 * All windows of the menus and of the film studio. There is one manager, windowManager. No function of its own makes it:
 * everybody who needs it looks whether the pointer is null, and makes it then.
 *
 * A window is an index that WindowManager_open returns. It gets its text later.
 */
typedef struct WindowManager {
    Window windows[WINDOW_COUNT];
} WindowManager;

/* sizeof is 0x1000. */

/*
 * The steps of a menu. A step is a function without parameters that is called once per frame until it names another one:
 *
 *     void menu_fadeIn()
 *     {
 *         if (!steps.begun) { opacity = 0.0f; steps.begun = true; }
 *         if (opacity >= 1.0f) StepRunner_change(&steps, menu_choose);
 *         opacity = StepRunner_increase(&steps, opacity, 0.08f, 1.0f);
 *     }
 *
 * Seven menus and screens have one as a variable, for example the pause menu (pauseMenu_step) and the costume menu (costumeMenu_step).
 */
typedef void (*Step)(void);

typedef struct StepRunner {
    Step step;
    b8 begun;               /* 0x04: the step sets it when it has done what belongs into its first frame */
    b8 isRunning;           /* 0x05: there is a step */
} StepRunner;

/* sizeof is 8. */

/* What LayoutPlayer_advance does at the last frame. */
enum LayoutPlayMode {
    LAYOUT_PLAY_ONCE = 0,   /* stays there */
    LAYOUT_PLAY_LOOP = 1    /* begins again */
};

/* Plays the motion of a layout. Its only user is boss::Cutin, a picture that comes in during the fight with a boss. */
typedef struct LayoutPlayer {
    Layout *layout;
    b8 isLoaded;            /* 0x04 */
    b8 hasEnded;            /* 0x05: the last frame was reached; never set in a loop */
    f32 frame;              /* 0x08 */
    f32 lastFrame;          /* 0x0C: length of the layout minus 1 */
    s32 mode;               /* 0x10: LayoutPlayMode */
} LayoutPlayer;

/* sizeof is 0x14. */

#ifdef __cplusplus
extern "C" {
#endif

extern WindowManager *windowManager;    /* null until somebody needs it */

/* The index of a window that is not open, -1 if all are. */
s32 WindowManager_findFree(WindowManager *self);
/* The layout with this name in the file ui_static, which is always loaded; null if there is none. */
const LayoutFile *WindowManager_findLayout(WindowManager *self, const char *name);
/* The compiler makes two copies of each constructor and destructor; the one with _base has no caller. */
void WindowManager_construct_base(WindowManager *self);
void WindowManager_construct(WindowManager *self);
void WindowManager_destruct_base(WindowManager *self);
void WindowManager_destruct(WindowManager *self);
/* Opens a window of a WindowKind and returns its index. The layer is the number of the SpriteLayer that draws the frame. */
s32 WindowManager_open(WindowManager *self, s32 kind, s32 layer);
void WindowManager_close(WindowManager *self, s32 index);
void WindowManager_closeAll(WindowManager *self);
/* Fades the frame: 0 invisible, 1 opaque. The text has an opacity of its own (WindowManager_setTextOpacity). */
void WindowManager_setFrameOpacity(WindowManager *self, s32 index, f32 opacity);
/* Gives the frame its four edges. Not for the kinds 0, 1 and 5. */
void WindowManager_setRect(WindowManager *self, s32 index, f32 left, f32 top, f32 right, f32 bottom);
/* Moves the frame away from the place that its file gives it. Not for the kinds 0, 1 and 5. */
void WindowManager_setOffset(WindowManager *self, s32 index, f32 x, f32 y);
/* Shows a text that is given as UTF-8 in place of the last one. The group is the list of texts that the new one joins. */
void WindowManager_showText(WindowManager *self, u32 index, const char *group, const char *text);
/* Shows the text with a key from a text file in place of the last one; style is a name in font_desc.exdb ("default"). */
void WindowManager_showMessage(WindowManager *self, u32 index, const char *file, const char *key, QuadwordPair style);

/* The functions for the text do nothing if the window is not open or has no text. */
void WindowManager_setTextInstant(WindowManager *self, s32 index, u8 instant);      /* all letters come at once */
void WindowManager_setTextStays(WindowManager *self, s32 index, u8 stays);          /* it does not go on after its last letter */
void WindowManager_setTextCentred(WindowManager *self, s32 index, u8 centred);
void WindowManager_setTextColor(WindowManager *self, s32 index, SimdVector color);  /* four numbers from 0 to 1 */
s32 WindowManager_getText(WindowManager *self, s32 index);                          /* the handle, 0 if it is not open */
f32 WindowManager_setTextOpacity(WindowManager *self, s32 index, f32 opacity);      /* returns the last opacity */
s32 WindowManager_hasTextEnded(WindowManager *self, s32 index);     /* by itself or by a button; the window must have a text */
/* x and y: scale of the letters. Only for texts with the style "default": the others keep the size of their style. */
void WindowManager_setTextSize(WindowManager *self, s32 index, SimdVector size);
void WindowManager_setTextPlace(WindowManager *self, s32 index, SimdVector place);  /* x and y: parts of the screen */
void WindowManager_setTextOffset(WindowManager *self, s32 index, SimdVector offset);    /* the same from the corner of the window */

void StepRunner_construct_base(StepRunner *self);
void StepRunner_construct(StepRunner *self);
void StepRunner_destruct_base(StepRunner *self);
void StepRunner_destruct(StepRunner *self);
/* Calls the step, if there is one. */
void StepRunner_run(StepRunner *self);
/* Sets the first step of a menu. The same code as StepRunner_change. */
void StepRunner_start(StepRunner *self, Step step);
/* Sets the step for the next frames. */
void StepRunner_change(StepRunner *self, Step step);
void StepRunner_stop(StepRunner *self);

/* Counters and fades for the steps; none of them looks at the object. The new value stops at the limit ... */
s32 StepRunner_increaseInt(StepRunner *self, s32 value, s32 amount, s32 limit);
s32 StepRunner_decreaseInt(StepRunner *self, s32 value, s32 amount, s32 limit);
f32 StepRunner_increase(StepRunner *self, f32 value, f32 amount, f32 limit);
f32 StepRunner_decrease(StepRunner *self, f32 value, f32 amount, f32 limit);
/* ... or becomes `other` when it would pass the limit: in a list of 7 entries 6 comes before 0 and 0 after 6. */
s32 StepRunner_cycleUpInt(StepRunner *self, s32 value, s32 amount, s32 limit, s32 other);
s32 StepRunner_cycleDownInt(StepRunner *self, s32 value, s32 amount, s32 limit, s32 other);
f32 StepRunner_cycleUp(StepRunner *self, f32 value, f32 amount, f32 limit, f32 other);
f32 StepRunner_cycleDown(StepRunner *self, f32 value, f32 amount, f32 limit, f32 other);

void LayoutPlayer_construct_base(LayoutPlayer *self);
void LayoutPlayer_construct(LayoutPlayer *self);
/* The destructor frees nothing: call LayoutPlayer_unload before. */
void LayoutPlayer_destruct_base(LayoutPlayer *self);
void LayoutPlayer_destruct(LayoutPlayer *self);
/* Makes the layout, its pictures in a SpriteLayer and not shown yet. Does nothing if there is one already. */
void LayoutPlayer_load(LayoutPlayer *self, const LayoutFile *file, s32 layer);
void LayoutPlayer_unload(LayoutPlayer *self);
/* Begins at a frame; mode is a LayoutPlayMode. */
void LayoutPlayer_play(LayoutPlayer *self, s32 mode, f32 frame);
/* Shows the pictures as they are at the present frame. */
void LayoutPlayer_draw(LayoutPlayer *self);
/* Goes on by one frame and returns the new one. */
f32 LayoutPlayer_advance(LayoutPlayer *self);
u8 LayoutPlayer_hasEnded(LayoutPlayer *self);

#ifdef __cplusplus
}
#endif

#endif
