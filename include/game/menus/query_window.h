#ifndef GAME_MENUS_QUERY_WINDOW_H
#define GAME_MENUS_QUERY_WINDOW_H

/*
 * The window with a question and the choice between "yes" and "no" (YesNoWindow), and a screen that shows nothing but one
 * such question (QueryScreen). C++ only.
 *
 * A menu makes a YesNoWindow, calls update and draw in each frame, and waits for isClosed. Then getAnswer says what the
 * player chose, and the menu deletes the window. The window reads the first controller itself: LEFT is "yes", RIGHT is
 * "no", CROSS or CIRCLE takes the choice, TRIANGLE or SQUARE closes the window without one.
 */

#include "game/menus/modal_screen.h"
#include "game/menus/parts.h"

enum YesNoAnswer {
    ANSWER_YES = 0,
    ANSWER_NO = 1,
    ANSWER_CANCELLED = 2
};

/* What is behind the question: the kinds of windows that WindowManager_open makes. */
enum TextWindowKind {
    WINDOW_PLAIN = 0,               /* layout "ui_window" */
    WINDOW_TYPE_A = 1,              /* "wnd_type_a" */
    WINDOW_TYPE_C = 3,              /* "wnd_type_c" */
    WINDOW_LARGE = 4,               /* "textwindow_l" */
    WINDOW_NONE = 5                 /* only a text; for a menu that shows the question itself */
};

/* Everything that belongs to one window. sizeof is 0x100. */
struct YesNoWindowImpl {
    simd::Octaword file, key;       /* 0x00: where the question is among the texts; an empty file: no question */
    s32 kind;                       /* 0x40: TextWindowKind */
    bool beginsAtYes;               /* 0x44: the choice at first */
    UiLayout *layout;               /* 0x48: "ui_yesno" with the parts "yes1" and "no1" */
    Pointer *pointer;               /* 0x4C */
    UiLayout *buttonHelp;           /* 0x50: "ui_button_help", or null */
    s32 textWindow;                 /* 0x54: its number in the list of windows windowManager; -1 when it is closed */
    s32 parts[2];                   /* 0x58: the numbers of "yes1" and "no1", by choice */
    s32 choice;                     /* 0x60: ANSWER_YES or ANSWER_NO, where the pointer is */
    f32 opacity;                    /* 0x64: 0 to 1 */
    bool isOpen;                    /* 0x68: waits for an answer; false: it fades out */
    bool isClosed;                  /* 0x69: it has faded out */
    bool canCancel;                 /* 0x6A: always true in this file */
    s32 helpTime;                   /* 0x6C: the frame of buttonHelp, 0 to 10; it comes in and goes with the window */
    s32 answer;                     /* 0x70: YesNoAnswer */
    /* names of sounds */
    simd::Octaword openSound;       /* 0x80 */
    simd::Octaword moveSound;       /* 0xA0 */
    simd::Octaword acceptSound;     /* 0xC0 */
    simd::Octaword cancelSound;     /* 0xE0: also for "no" */
};

/* What the menus have in their hands. */
struct YesNoWindow {
    YesNoWindowImpl *impl;
};

/* Takes the answer. */
typedef void (*AnswerFunction)(s32 answer);

/*
 * Asks one question and hands the answer to a function. The objects "fortune" and "cinema" of a stage open it
 * (ScreenLauncherEntity_create), and tutorialExit_create with a question about the tutorial. The owner is a ScreenLauncherEntity. sizeof is 0x60.
 */
struct QueryScreen : ModalScreen {
    simd::Octaword file, key;       /* 0x10: as in YesNoWindowImpl */
    AnswerFunction onAnswer;        /* 0x50 */
    bool beginsAtYes;               /* 0x54 */
    YesNoWindow *window;            /* 0x58: null while the question is not shown */

    virtual ~QueryScreen();
    virtual void draw();
    virtual void update();
};

extern "C" {
/* The constructor opens the window. file and key are where the question is among the texts, null for none. */
void YesNoWindow_construct(YesNoWindow *self, const char *file, const char *key, s32 kind, bool beginsAtYes, bool hasButtonHelp);
void YesNoWindow_destruct(YesNoWindow *self);
void YesNoWindow_update(YesNoWindow *self);
void YesNoWindow_draw(YesNoWindow *self);
bool YesNoWindow_isClosed(YesNoWindow *self);
s32 YesNoWindow_getAnswer(YesNoWindow *self);
void YesNoWindow_move(YesNoWindow *self, f32 x, f32 y);

QueryScreen *QueryScreen_create(const char *file, const char *key, AnswerFunction onAnswer, bool beginsAtYes);
}

#endif
