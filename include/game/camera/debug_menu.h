#ifndef GAME_CAMERA_DEBUG_MENU_H
#define GAME_CAMERA_DEBUG_MENU_H

/*
 * The menus of the debug display, as the menus of the cameras use them. A menu is a list of lines (DebugMenuLines); opening it
 * puts it on top of the one that is open. The list copies each line, so the lines are made in place. The classes belong to
 * the area system (0x0015C008); their tables of virtual functions are the data named here.
 */

#include "common.h"

struct DebugMenuLines;

extern "C" {
void _ZN14DebugMenuItemsC1Ev(DebugMenuLines *self) throw();
void DebugMenuItems_destruct(DebugMenuLines *self) throw();
extern const void *DebugMenuItem_vtable[];    /* DebugMenuLine */
extern const void *DebugMenuItemTitle_vtable[];    /* DebugMenuText */
extern const void *DebugMenuItemChoice_vtable[];    /* DebugMenuChoice */
extern const void *DebugMenuItemBool_vtable[];    /* DebugMenuSwitch */
extern const void *DebugMenuItemInt_vtable[];    /* DebugMenuNumber */
extern const void *DebugMenuItemFloat_vtable[];    /* DebugMenuSlider */
extern const void *DebugMenuAction_vtable[];    /* DebugMenuListener */
}

/* The lines of a menu that is about to be opened. */
struct DebugMenuLines {
    void *lines;

    DebugMenuLines() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenuLines() { DebugMenuItems_destruct(this); }
};

struct DebugMenuLine {
    const void **vtable;
    const char *text;

    DebugMenuLine(const char *t) : vtable(DebugMenuItem_vtable), text(t) {}
    ~DebugMenuLine() { vtable = DebugMenuItem_vtable; }
};

/* A line that cannot do anything: a separator. */
struct DebugMenuText : DebugMenuLine {
    DebugMenuText(const char *text) : DebugMenuLine(text) { vtable = DebugMenuItemTitle_vtable; }
};

/* A line to choose with CIRCLE. */
struct DebugMenuChoice : DebugMenuLine {
    DebugMenuChoice(const char *text) : DebugMenuLine(text) { vtable = DebugMenuItemChoice_vtable; }
};

/* Left and right switch something off and on. */
struct DebugMenuSwitch : DebugMenuLine {
    bool *value;

    DebugMenuSwitch(const char *text, bool *v) : DebugMenuLine(text)
    {
        vtable = DebugMenuItemBool_vtable;
        value = v;
    }
};

/* Left and right change a number by one step. */
struct DebugMenuNumber : DebugMenuLine {
    s32 *value;
    s32 lowest, highest, step;

    DebugMenuNumber(const char *text, s32 *v, s32 low, s32 high, s32 by) : DebugMenuLine(text)
    {
        vtable = DebugMenuItemInt_vtable;
        value = v;
        lowest = low;
        highest = high;
        step = by;
    }
};

/* The same for a number with a fraction. */
struct DebugMenuSlider : DebugMenuLine {
    f32 *const value;
    f32 lowest, highest, step;

    DebugMenuSlider(const char *text, f32 *v, f32 low, f32 high, f32 by) : DebugMenuLine(text), value(v)
    {
        vtable = DebugMenuItemFloat_vtable;
        lowest = low;
        highest = high;
        step = by;
    }
};

/* Is called when the menu closes. The menu keeps a copy. */
struct DebugMenuListener {
    const void **vtable;
    s32 unused;

    DebugMenuListener(const void **table) : vtable(table) {}
    ~DebugMenuListener() { vtable = DebugMenuAction_vtable; }
};

struct DebugMenu;

extern "C" {
void DebugMenuItems_add(DebugMenuLines *self, const DebugMenuLine &line) throw();    /* adds a copy of the line */

DebugMenu *debugMenu_get() throw();                         /* the menu that everybody uses */
void DebugMenu_push(DebugMenu *, s32 x, s32 y, s32 width, s32 height, DebugMenuLines *) throw(); /* opens one on top */
void DebugMenu_onWindowClose(DebugMenu *, const DebugMenuListener &) throw();
void DebugMenu_setTitle(DebugMenu *, const char *title) throw();
void DebugMenu_closeWindow(DebugMenu *) throw();                    /* closes the one on top */
s32 DebugMenu_select(DebugMenu *, s32 line) throw();           /* moves the mark to this line */
s32 DebugMenu_getSelected(DebugMenu *) throw();                     /* the number of the marked line */
const char *DebugMenu_getSelectedLabel(DebugMenu *) throw();             /* its text, or 0 */
}

#endif
