#ifndef GAME_SCREEN_MENU_KEYS_H
#define GAME_SCREEN_MENU_KEYS_H

#include "game/types.h"
#include "game/screen/pad_input.h"

/*
 * The controller as the menus see it: one key at a time, whichever button or stick it came from, and repeated while it is
 * held. A menu asks every frame:
 *
 *     if (MenuKeys_get(&menuKeys[0], KEY_REPEAT_FASTER) == MENU_KEY_DOWN) ...
 *     else if (MenuKeys_get(&menuKeys[0], KEY_REPEAT_NONE) == MENU_KEY_ACCEPT) ...
 */
enum MenuKey {
    MENU_KEY_NONE = 0,
    MENU_KEY_UP = 1,        /* 1 to 4: the direction buttons or the left stick */
    MENU_KEY_DOWN = 2,
    MENU_KEY_LEFT = 3,
    MENU_KEY_RIGHT = 4,
    MENU_KEY_ACCEPT = 5,    /* CIRCLE or CROSS: the usual sound is COM3_NSYS_OK */
    MENU_KEY_BACK = 6,      /* TRIANGLE or SQUARE: the usual sound is COM3_NSYS_Cansel */
    MENU_KEY_PREVIOUS = 7,  /* L1 or L2: several lists take it like LEFT */
    MENU_KEY_NEXT = 8,      /* R1 or R2: several lists take it like RIGHT */
    MENU_KEY_START = 9,
    MENU_KEY_SELECT = 10
};

/* How often MenuKeys_get reports a key again while it is held. Repeats begin when it has been held for more than 20 frames. */
enum KeyRepeat {
    KEY_REPEAT_NONE = 0,    /* only when it is pressed */
    KEY_REPEAT_SLOW = 1,    /* every 16 frames */
    KEY_REPEAT_MEDIUM = 2,  /* every 8 frames */
    KEY_REPEAT_FAST = 3,    /* every 4 frames */
    KEY_REPEAT_FASTER = 4   /* every 4 frames, after 60 frames every 2 */
};

/* The menu key of one controller. */
typedef struct MenuKeys {
    s32 key;                /* 0x00: MenuKey that is held in this frame */
    b8 isNew;               /* 0x04: it was not held one frame ago */
    s32 lastKey;            /* 0x08: the same as key; the next update compares with it */
    s32 heldFrames;         /* 0x0C: frames since the key was pressed, 0 in the first one; keeps its value when it is released */
} MenuKeys;

/* sizeof is 0x10. */

#ifdef __cplusplus
extern "C" {
#endif

extern MenuKeys menuKeys[2];        /* one for each controller */

/* Forgets the key that is held. */
void MenuKeys_reset(MenuKeys *self);
/* The body of the constructor. */
void MenuKeys_init(MenuKeys *self);
/* The key that was pressed in this frame, or is due for a repeat (KeyRepeat). MENU_KEY_NONE if there is none. */
s32 MenuKeys_get(MenuKeys *self, s32 repeat);
/* Takes the key that is held in this frame (MenuKey). */
void MenuKeys_update(MenuKeys *self, s32 key);
/* Updates the keys of both controllers; the main loop calls it once per frame. */
void menuKeys_update(void);
/* The first values of menuKeys, at the start of the program. */
void menuKeys_initializeVariables(s32 initialize, s32 priority);
void menuKeys_initialize(void);

/* The menu key (MenuKey) for the buttons that are held and the left stick. */
s32 PadInput_getMenuKey(const PadInput *input);

#ifdef __cplusplus
}
#endif

#endif
