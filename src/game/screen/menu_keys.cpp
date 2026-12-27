/*
 * The keys of the menus: turns the buttons and the left stick of each controller into one of ten keys and repeats a key
 * that is held. Nearly every menu, page and dialog of the game reads its input here.
 */
#include "game/screen/menu_keys.h"

/* How far the stick must be pushed to count as a direction: PadStick, after the dead zone was taken off. */
#define STICK_LIMIT 0.8f

extern "C" {
extern PadInput pads_states[2];      /* what the controllers do in this frame */

static inline void reset(MenuKeys *self)
{
    self->key = MENU_KEY_NONE;
    self->isNew = false;
    self->lastKey = MENU_KEY_NONE;
    self->heldFrames = 0;
}

void MenuKeys_reset(MenuKeys *self)
{
    reset(self);
}

void MenuKeys_init(MenuKeys *self)
{
    self->heldFrames = 0;
    reset(self);
}

/*
 * Menus call it every frame, often several times: with a repeat for the directions, mostly with KEY_REPEAT_NONE for the
 * other keys. Asking changes nothing, so two menus can see the same key.
 */
s32 MenuKeys_get(MenuKeys *self, s32 repeat)
{
    bool report = self->isNew;

    if (repeat == KEY_REPEAT_FASTER && self->heldFrames > 60) {
        report |= !(self->heldFrames & 1);
    } else if (self->heldFrames > 20) {
        if (repeat == KEY_REPEAT_SLOW)
            report |= !(self->heldFrames & 15);
        else if (repeat == KEY_REPEAT_MEDIUM)
            report |= !(self->heldFrames & 7);
        else if (repeat != KEY_REPEAT_NONE) /* FAST, and FASTER in its first 60 frames */
            report |= !(self->heldFrames & 3);
    }
    return report ? self->key : MENU_KEY_NONE;
}

void MenuKeys_update(MenuKeys *self, s32 key)
{
    if (key != MENU_KEY_NONE) {
        if (self->lastKey == key) {
            self->isNew = false;
            self->heldFrames++;
        } else {
            self->lastKey = key;
            self->key = key;
            self->heldFrames = 0;
            self->isNew = true;
        }
    } else {
        self->lastKey = MENU_KEY_NONE;
        self->key = MENU_KEY_NONE;
        self->isNew = false;
    }
}

/* Called by game_update, a step of the main loop, right after the controllers were read. */
void menuKeys_update()
{
    MenuKeys_update(&menuKeys[0], PadInput_getMenuKey(&pads_states[0]));
    MenuKeys_update(&menuKeys[1], PadInput_getMenuKey(&pads_states[1]));
}

/* The compiler makes this one and menuKeys_initialize for the variables of a file that have a constructor. */
void menuKeys_initializeVariables(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        MenuKeys *keys = menuKeys;
        for (s32 left = 1; left != -1; --left)
            MenuKeys_init(keys++);
    }
}

void menuKeys_initialize()
{
    menuKeys_initializeVariables(1, 0xFFFF);
}

static inline bool isHeld(u32 held, u32 button)
{
    return held & button;
}

/*
 * If several buttons are down, the first one in this order counts: the menus never see two keys at once. The left stick
 * counts like the direction buttons.
 */
s32 PadInput_getMenuKey(const PadInput *input)
{
    u32 held = input->held;

    if (isHeld(held, PAD_START))
        return MENU_KEY_START;
    if (isHeld(held, PAD_SELECT))
        return MENU_KEY_SELECT;
    if (isHeld(held, PAD_CIRCLE) || isHeld(held, PAD_CROSS))
        return MENU_KEY_ACCEPT;
    if (isHeld(held, PAD_TRIANGLE) || isHeld(held, PAD_SQUARE))
        return MENU_KEY_BACK;
    if (isHeld(held, PAD_L1) || isHeld(held, PAD_L2))
        return MENU_KEY_PREVIOUS;
    if (isHeld(held, PAD_R1) || isHeld(held, PAD_R2))
        return MENU_KEY_NEXT;
    if (isHeld(held, PAD_UP) || input->left.y < -STICK_LIMIT)
        return MENU_KEY_UP;
    if (isHeld(held, PAD_DOWN) || input->left.y > STICK_LIMIT)
        return MENU_KEY_DOWN;
    if (isHeld(held, PAD_LEFT) || input->left.x < -STICK_LIMIT)
        return MENU_KEY_LEFT;
    if (isHeld(held, PAD_RIGHT) || input->left.x > STICK_LIMIT)
        return MENU_KEY_RIGHT;
    return MENU_KEY_NONE;
}
}
