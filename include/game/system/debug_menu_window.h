#ifndef GAME_SYSTEM_DEBUG_MENU_WINDOW_H
#define GAME_SYSTEM_DEBUG_MENU_WINDOW_H

#include "common.h"

/*
 * The menus of the developers: a stack of windows with a list of entries. Only the window on top is drawn and gets the
 * buttons. Nearly twenty places of the game open one, for example the menu of the bosses (boss_debugMenu_open), those for the cameras
 * (cameraMenu_open) and for the settings (preference_openMenu). In the finished game most of them probably cannot be reached, and the
 * letters are not drawn (see DebugText below), but everything else still works.
 *
 * To open a window: make a DebugMenuItems, add the entries, hand it to DebugMenu_open or DebugMenu_push, then set the title
 * and what happens on closing. Entries and actions are always copied, so all of these may stand on the stack.
 *
 * Buttons: UP, DOWN one entry; R1, R2 half a window; LEFT, RIGHT change the value (ten steps with L1, a hundred
 * with L2, a thousand with both, and five times as many after a second); CROSS or CIRCLE choose; SQUARE closes the window; TRIANGLE
 * folds it to its title, hides it, shows it again.
 */

/* One entry of a menu. The classes below it add a pointer to the value they change; each menu brings its own or uses the ones
 * for a headline, a switch, an s32 or an f32. */
struct DebugMenuItem {
    const char *label;          /* 0x04 */

    virtual DebugMenuItem *clone() = 0;     /* 0x00 */
    virtual void choose() {}                /* 0x04: CROSS or CIRCLE */
    virtual void decrease() {}              /* 0x08: LEFT */
    virtual void increase() {}              /* 0x0C: RIGHT */
    virtual void update() {}                /* 0x10: each picture while the cursor is here */
    virtual const char *getLabel() { return label; }                        /* 0x14 */
    virtual const char *getValue(char *buffer) { return ""; }               /* 0x18: the text at the right border */
    virtual s32 isEnabled() { return true; }    /* 0x1C: 0 for headlines, where the cursor is only a frame; the lowest byte counts */
    virtual ~DebugMenuItem() {}             /* 0x20, and with delete 0x24 */
};

/* What happens when a window or the menu closes. */
struct DebugMenuAction {
    virtual DebugMenuAction *clone() = 0;   /* 0x00 */
    virtual void run() = 0;                 /* 0x04 */
    virtual ~DebugMenuAction() {}           /* 0x08, and with delete 0x0C */
};

/* The entries for a new window. They belong to the list and are deleted with it. */
struct DebugMenuItems {
    struct OwnedItems *items;   /* made with new: a std::vector that deletes its elements */

    DebugMenuItems();
    ~DebugMenuItems();
};

/* All functions of the menu take this object, but it is empty: the state is the global debugMenu_state. Some callers use a copy. */
struct DebugMenu {
    u8 unused;
};

/*
 * The output of the developers' texts on the screen. In the finished game all its functions are empty.
 */
struct DebugText {
    u8 unused;

    DebugText();
};

extern "C" {

/* Adds a copy of the entry at the end. */
void DebugMenuItems_add(DebugMenuItems *self, DebugMenuItem *item);
DebugMenuItem *DebugMenuItems_get(const DebugMenuItems *self, s32 index);
s32 DebugMenuItems_count(const DebugMenuItems *self);

/* The one menu; made at the first call. */
DebugMenu *debugMenu_get();

/* Once for each picture, from debug_updateDisplays: the buttons, then the drawing into this view. */
void DebugMenu_update(DebugMenu *self);
void DebugMenu_draw(DebugMenu *self, void *view);

/* Opens the first window; false, and nothing happens, if one is open already. x, y, width and height in pixels. The height is
 * reduced to whole entries of 20 pixels, and to as many as there are. */
bool DebugMenu_open(DebugMenu *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items);
/* Opens a window above the one that is open. If none is, it is drawn and gets the buttons, but SQUARE does not close it. */
void DebugMenu_push(DebugMenu *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items);
/* Title of the window on top, at most 34 characters (not checked). */
void DebugMenu_setTitle(DebugMenu *self, const char *title);
/* What to do when the window on top is closed with DebugMenu_closeWindow. */
void DebugMenu_onWindowClose(DebugMenu *self, DebugMenuAction *action);
/* Closes the window on top, as SQUARE does. With the last one the whole menu closes. */
void DebugMenu_closeWindow(DebugMenu *self);
/* Closes all windows. Their own actions are not carried out. */
void DebugMenu_close(DebugMenu *self);
bool DebugMenu_isOpen(DebugMenu *self);

/* The entry under the cursor, counted from 0; -1 if no window is open. */
s32 DebugMenu_getSelected(DebugMenu *self);
/* Its text; 0 if no window is open. */
const char *DebugMenu_getSelectedLabel(DebugMenu *self);
/* Moves the cursor to this entry; false if there is none. */
bool DebugMenu_select(DebugMenu *self, s32 index);

/* Nobody calls these four. */
void DebugMenu_reset(DebugMenu *self);          /* empty */
void DebugMenu_onClose(DebugMenu *self, DebugMenuAction *action);   /* what to do when the whole menu closes */
void DebugMenu_setHidden(DebugMenu *self, bool hidden);
void DebugMenu_replaceItems(DebugMenu *self, DebugMenuItems items); /* other entries for the window on top */

DebugText *debugText_get();
void DebugText_setColor(DebugText *self, s32 color);            /* red in the lowest byte, then green, blue, opacity */
void DebugText_moveTo(DebugText *self, s32 x, s32 y);           /* pixels */
void DebugText_setDepth(DebugText *self, s32 depth);
void DebugText_print(DebugText *self, ...);                     /* a format and its values, as for printf */
void DebugText_draw(DebugText *self, void *view);               /* once for each picture */
s32 DebugText_getWidth(const char *text);                       /* pixels; always 1 in the finished game */

}

#endif
