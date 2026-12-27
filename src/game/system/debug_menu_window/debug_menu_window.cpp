/*
 * The windows with lists of entries for the menus of the developers (see the header): what the buttons do, the drawing, and
 * the stack of windows. At the end stand the output functions for the developers' texts, which are empty in the finished game.
 *
 * The folder of this file has a build.flags of its own: the paths of the standard library, and two options without which the
 * compiler decides differently what of the library it puts inline (-finline-limit=400) and how it addresses the members
 * (-fforce-addr). From std::vector it makes the member functions that the list of entries needs.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1          /* containers take their memory from malloc */
#include <algorithm>
#include <vector>
#include "game/system/debug_menu_window.h"
#include "game/system/pad_input.h"

enum {
    ROW_HEIGHT = 20,            /* pixels for one entry, also for the title */
    REPEAT_DELAY = 20           /* pictures until a button that is held repeats */
};

/* The numbers of the buttons: the bits of PadButton. */
enum ButtonNumber {
    BUTTON_UP = 2,
    BUTTON_DOWN = 3,
    BUTTON_LEFT = 4,
    BUTTON_RIGHT = 5,
    BUTTON_TRIANGLE = 6,
    BUTTON_SQUARE = 8,
    BUTTON_L1 = 10,
    BUTTON_L2 = 11,
    BUTTON_R1 = 13,
    BUTTON_R2 = 14,
    BUTTONS = 16
};

/* For how many pictures each button has been held, on the first or the second controller. */
struct ButtonTimes {
    s32 times[BUTTONS];
};

struct DeleteItem {
    void operator()(DebugMenuItem *item) const { delete item; }
};

/* What a DebugMenuItems holds: a list that deletes its entries. */
struct OwnedItems : std::vector<DebugMenuItem *> {
    ~OwnedItems() { std::for_each(begin(), end(), DeleteItem()); }
};

/* Fills items with copies of all entries of source. What was in it must have been deleted before.
 * matching device: always_inline, because with the limit in build.flags it would become a function of its own. */
static inline __attribute__((always_inline)) void copyItems(std::vector<DebugMenuItem *> &items, const DebugMenuItems &source)
{
    s32 count = DebugMenuItems_count(&source);
    items.resize(count);
    for (s32 i = 0; i < count; i++) {
        DebugMenuItem *&item = items[i];
        item = DebugMenuItems_get(&source, i)->clone();
    }
}

/* This one is in item_insert/debug_menu_item_insert.cpp: it matches only with a higher limit for inline functions. */
extern template void std::vector<DebugMenuItem *>::_M_insert_aux(std::vector<DebugMenuItem *>::iterator, DebugMenuItem *const &);

/* One window of the stack, 0x54 bytes. */
struct DebugMenuWindow {
    std::vector<DebugMenuItem *> items;     /* 0x00 */
    s32 rows;                   /* 0x0C: entries shown at once */
    s32 top;                    /* 0x10: number of the first entry shown */
    s32 cursor;                 /* 0x14: row of the cursor, counted from top */
    s32 x, y;                   /* 0x18: of the box with the entries; the title is above it */
    s32 width, height;          /* 0x20 */
    DebugMenuAction *onClose;   /* 0x28: 0 for none */
    DebugMenuWindow *below;     /* 0x2C: the window that comes back when this one closes */
    bool isNew;                 /* 0x30: in its first picture CROSS, CIRCLE and TRIANGLE still belong to what opened it */
    char title[0x23];           /* 0x31 */

    /* Copies the entries. The place and the window below are set afterwards.
     * matching device: the loop is written out, because with copyItems this constructor would be put inline. */
    DebugMenuWindow(const DebugMenuItems &source)
    {
        s32 count = DebugMenuItems_count(&source);
        items.resize(count);
        for (s32 i = 0; i < count; i++) {
            DebugMenuItem *&item = items[i];
            item = DebugMenuItems_get(&source, i)->clone();
        }
        onClose = 0;
        isNew = true;
        title[0] = 0;
    }

    ~DebugMenuWindow()
    {
        if (onClose) {
            delete onClose;
            onClose = 0;
        }
        u32 i = 0;
        while (i < items.size())
            delete items[i++];
    }

    DebugMenuItem *selected() { return items[cursor + top]; }
};

/* An entry that only shows a text at the right border, which it keeps itself; playerDebug_openMenu shows an angle with it. It is a
 * DebugMenuItem, written without virtual functions because its table stands in the data of the game. */
struct DebugMenuText {
    const void **functions;     /* 0x00 */
    const char *label;          /* 0x04 */
    char text[0x20];            /* 0x08 */
};

/* The whole menu, 0x54 bytes; there is only debugMenu_state. */
struct DebugMenuState {
    ButtonTimes buttons;        /* 0x00 */
    bool folded;                /* 0x40: only the title is drawn */
    bool hidden;                /* 0x41: nothing is drawn. Both also switch off all buttons except TRIANGLE */
    s32 height;                 /* 0x44: of the window on top when it was last drawn, 0 before; nobody reads it */
    DebugMenuWindow *window;    /* 0x48: on top; 0: the menu is closed */
    DebugMenuWindow *first;     /* 0x4C: the one from DebugMenuState_open; 0 if the menu was opened with push */
    DebugMenuAction *onClose;   /* 0x50: for the whole menu; 0 for none */
};

/* The state that menuKeys_update makes from a controller for the menus. */
struct MenuInput {
    u8 unknown_00[0x10];
};

enum {
    MENU_CHOOSE = 5             /* CROSS or CIRCLE */
};

enum {
    GS_ALPHA_1 = 0x42,          /* registers of the graphics chip: how to blend with the picture */
    GS_TEST_1 = 0x47            /* and which points to leave out */
};

extern "C" {

extern DebugMenuState debugMenu_state;
extern DebugMenu *debugMenu;
extern char debugMenu_valueText[];
extern PadInputs pads_states;
extern MenuInput menuKeys[2];
extern s32 pictureHeight;          /* height of the screen in pixels */
extern const char D_006CD338[]; /* "saru3" */
extern const char D_006CD3D8[]; /* "" */
extern const void *DebugMenuItem_vtable[], *DebugMenuText_vtable[];

char *strcpy(char *to, const char *from);
s32 MenuKeys_get(MenuInput *input, s32 repeat);    /* what was chosen in this picture; repeat 0: only at the first press */

/* The graphics library. A packet is a list of commands for the graphics chip; each function returns its new end. */
void GsState_construct(void *settings);
void *RenderContext_getState(void *view, void *settings);
s32 RenderContext_useState(void *view, void *layer);
u64 *RenderContext_beginPacket(void *view, f32 depth);              /* begins a packet */
void RenderContext_endPacket(void *view, u64 *packet);            /* ends it */
u64 *dmaPacket_addGsRegister(u64 *packet, u64 address, u64 value); /* sets a register of the chip */
u64 gs_packXyz(s32 x, s32 y, s32 z);                 /* a corner; x and y in sixteenths of a pixel */
u64 gs_packRgbaq(s32 red, s32 green, s32 blue, s32 opacity, f32 q);    /* opacity 0x80 is opaque */
u64 *dmaPacket_addSprite(u64 *packet, u64 corner, u64 opposite, u64 color);   /* a rectangle */
u64 *dmaPacket_addLine(u64 *packet, u64 from, u64 to, u64 color);           /* a line */

void DebugMenuState_reset(DebugMenuState *self);
void DebugMenuState_update(DebugMenuState *self);
void DebugMenuState_draw(DebugMenuState *self, void *view);
bool DebugMenuState_open(DebugMenuState *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items);
void DebugMenuState_push(DebugMenuState *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items);
void DebugMenuState_setTitle(DebugMenuState *self, const char *title);
void DebugMenuState_replaceItems(DebugMenuState *self, DebugMenuItems source);
void DebugMenuState_onClose(DebugMenuState *self, DebugMenuAction *action);
void DebugMenuState_onWindowClose(DebugMenuState *self, DebugMenuAction *action);
void DebugMenuState_closeWindow(DebugMenuState *self);
void DebugMenuState_fitRows(DebugMenuState *self);
void DebugMenuState_setHidden(DebugMenuState *self, s32 hidden);
void DebugMenuState_close(DebugMenuState *self);
bool DebugMenuState_isOpen(DebugMenuState *self);
void DebugMenuState_deleteWindows(DebugMenuState *self);
bool DebugMenuState_select(DebugMenuState *self, s32 index);
s32 DebugMenuState_getSelected(DebugMenuState *self);
const char *DebugMenuState_getSelectedLabel(DebugMenuState *self);

void DebugMenu_reset(DebugMenu *self)
{
    DebugMenuState_reset(&debugMenu_state);
}

void DebugMenu_update(DebugMenu *self)
{
    DebugMenuState_update(&debugMenu_state);
}

bool DebugMenu_open(DebugMenu *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items)
{
    return DebugMenuState_open(&debugMenu_state, x, y, width, height, items);
}

void DebugMenu_onClose(DebugMenu *self, DebugMenuAction *action)
{
    DebugMenuState_onClose(&debugMenu_state, action);
}

void DebugMenu_onWindowClose(DebugMenu *self, DebugMenuAction *action)
{
    DebugMenuState_onWindowClose(&debugMenu_state, action);
}

void DebugMenu_push(DebugMenu *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items)
{
    DebugMenuState_push(&debugMenu_state, x, y, width, height, items);
}

void DebugMenu_setTitle(DebugMenu *self, const char *title)
{
    DebugMenuState_setTitle(&debugMenu_state, title);
}

void DebugMenu_setHidden(DebugMenu *self, bool hidden)
{
    DebugMenuState_setHidden(&debugMenu_state, hidden);
}

void DebugMenu_close(DebugMenu *self)
{
    DebugMenuState_close(&debugMenu_state);
}

void DebugMenu_draw(DebugMenu *self, void *view)
{
    DebugMenuState_draw(&debugMenu_state, view);
}

bool DebugMenu_isOpen(DebugMenu *self)
{
    return DebugMenuState_isOpen(&debugMenu_state);
}

void DebugMenu_closeWindow(DebugMenu *self)
{
    DebugMenuState_closeWindow(&debugMenu_state);
}

const char *DebugMenu_getSelectedLabel(DebugMenu *self)
{
    return DebugMenuState_getSelectedLabel(&debugMenu_state);
}

s32 DebugMenu_getSelected(DebugMenu *self)
{
    return DebugMenuState_getSelected(&debugMenu_state);
}

bool DebugMenu_select(DebugMenu *self, s32 index)
{
    return DebugMenuState_select(&debugMenu_state, index);
}

void DebugMenu_replaceItems(DebugMenu *self, DebugMenuItems items)
{
    DebugMenuState_replaceItems(&debugMenu_state, items);
}

DebugMenu *debugMenu_get()
{
    if (!debugMenu)
        debugMenu = new DebugMenu;
    return debugMenu;
}

/* The chip counts from 2048, 2048 as the middle of the screen, which is 512 points wide. All of the menu has this depth. */
#define CORNER(x, y) gs_packXyz((x) << 4, (y) << 4, -15)

/* A filled rectangle with a frame; x and y from the upper left corner of the screen. */
u64 *debugMenu_drawBox(u64 *packet, s32 x, s32 y, s32 width, s32 height, u64 fill, u64 frame)
{
    x += 2048 - 512 / 2;
    s32 top = 2048 - pictureHeight / 2;
    top += y;
    packet = dmaPacket_addSprite(packet, CORNER(x, top), CORNER(x + width, top + height), fill);
    packet = dmaPacket_addLine(packet, CORNER(x, top), CORNER(x + width, top), frame);
    packet = dmaPacket_addLine(packet, CORNER(x + width, top), CORNER(x + width, top + height), frame);
    packet = dmaPacket_addLine(packet, CORNER(x, top + height), CORNER(x + width, top + height), frame);
    return dmaPacket_addLine(packet, CORNER(x, top), CORNER(x, top + height), frame);
}

/* Only the frame. */
u64 *debugMenu_drawFrame(u64 *packet, s32 x, s32 y, s32 width, s32 height, u64 color)
{
    s32 left = x + (2048 - 512 / 2);
    s32 top = 2048 - pictureHeight / 2;
    top += y;
    packet = dmaPacket_addLine(packet, CORNER(left, top), CORNER(left + width, top), color);
    packet = dmaPacket_addLine(packet, CORNER(left + width, top), CORNER(left + width, top + height), color);
    packet = dmaPacket_addLine(packet, CORNER(left, top + height), CORNER(left + width, top + height), color);
    return dmaPacket_addLine(packet, CORNER(left, top), CORNER(left, top + height), color);
}

/* Once for each picture while a window is open. */
void ButtonTimes_update(ButtonTimes *self)
{
    PadInput *first = &pads_states.first;
    PadInput *second = &pads_states.second;
    for (s32 i = 0; i < BUTTONS; i++) {
        s32 mask = 1 << i;
        if ((first->held & mask) || (second->held & mask))
            self->times[i]++;
        else
            self->times[i] = 0;
    }
}

bool ButtonTimes_isHeld(ButtonTimes *self, s32 button)
{
    return self->times[button] != 0;
}

s32 ButtonTimes_get(ButtonTimes *self, s32 button)
{
    return self->times[button];
}

/* Whether the button went down in this picture. */
bool ButtonTimes_isPressed(ButtonTimes *self, s32 button)
{
    return self->times[button] == 1;
}

bool ButtonTimes_isHeldFor(ButtonTimes *self, s32 button, s32 pictures);

/* True once every interval pictures, for the first time after delay pictures. */
bool ButtonTimes_repeats(ButtonTimes *self, s32 button, s32 delay, s32 interval)
{
    bool result = false;
    if (ButtonTimes_isHeldFor(self, button, delay))
        result = (self->times[button] - delay) % interval == 0;
    return result;
}

bool ButtonTimes_isHeldFor(ButtonTimes *self, s32 button, s32 pictures)
{
    return self->times[button] >= pictures;
}

/* Nobody calls this one. */
bool ButtonTimes_isPressedOrHeldFor(ButtonTimes *self, s32 button, s32 pictures)
{
    bool pressed = ButtonTimes_isPressed(self, button);
    return pressed | ButtonTimes_isHeldFor(self, button, pictures);
}

bool ButtonTimes_isPressedOrRepeats(ButtonTimes *self, s32 button, s32 delay, s32 interval)
{
    bool pressed = ButtonTimes_isPressed(self, button);
    return pressed | ButtonTimes_repeats(self, button, delay, interval);
}

/* Begins the delay again for all buttons that are down, without a new press. */
void ButtonTimes_restart(ButtonTimes *self)
{
    for (s32 i = 0; i < BUTTONS; i++) {
        if (self->times[i])
            self->times[i] = 2;
    }
}

/*
 * Draws the window on top: the title, the box, the row of the cursor (filled for an entry that can be used, else only a frame),
 * a scroll bar at the right if not all entries fit, and the entries, with their values at the right border.
 */
void DebugMenuState_draw(DebugMenuState *self, void *view)
{
    u8 settings[0x18];
    s32 cursor;
    u64 *packet;
    s32 titleWidth;
    s32 x, y, width, height;
    s32 cursorY;

    if (self->window == 0 || self->hidden)
        return;
    cursor = self->window->cursor;
    GsState_construct(settings);
    RenderContext_useState(view, RenderContext_getState(view, settings));
    packet = dmaPacket_addGsRegister(RenderContext_beginPacket(view, 0.0f), GS_TEST_1, 0x5000D);
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, 0x44);

    titleWidth = DebugText_getWidth(self->window->title);
    if (titleWidth) {
        const s32 margin[2] = { 2, 4 };
        width = titleWidth + 4;
        x = self->window->x;
        y = self->window->y - ROW_HEIGHT;
        packet = debugMenu_drawBox(packet, x, y, width, ROW_HEIGHT, gs_packRgbaq(0xF9, 0xF8, 0xF7, 0x70, 1.0f),
                                   gs_packRgbaq(0, 0, 0, 0x70, 1.0f));
        DebugText_setDepth(debugText_get(), -14);
        DebugText_setColor(debugText_get(), 0x80000000);
        DebugText_moveTo(debugText_get(), x + margin[0], y + margin[1]);
        DebugText_print(debugText_get(), "%s", self->window->title);
    }

    x = self->window->x;
    y = self->window->y;
    width = self->window->width;
    height = self->window->height;
    self->height = height;
    if (!self->folded) {
        cursorY = cursor * ROW_HEIGHT;
        packet = debugMenu_drawBox(packet, x, y, width, height, gs_packRgbaq(0xF9, 0xF8, 0xF7, 0x70, 1.0f),
                                   gs_packRgbaq(0, 0, 0, 0x70, 1.0f));
        if ((u8)self->window->items[cursor + self->window->top]->isEnabled())
            packet = debugMenu_drawBox(packet, x + 1, y + cursorY + 1, width - 2, ROW_HEIGHT,
                                       gs_packRgbaq(0xB6, 0xBD, 0xD2, 0x70, 1.0f), gs_packRgbaq(0xA, 0x24, 0x6A, 0x70, 1.0f));
        else
            packet = debugMenu_drawFrame(packet, x + 1, y + cursorY + 1, width - 2, ROW_HEIGHT,
                                         gs_packRgbaq(5, 0x12, 0x35, 0x70, 1.0f));

        if (self->window->rows != self->window->items.size()) {
            s32 barX = x + width;
            s32 handleY, handleHeight;
            packet = debugMenu_drawBox(packet, barX, y, 20, self->window->height, gs_packRgbaq(0xB6, 0xBD, 0xD2, 0x70, 1.0f),
                                       gs_packRgbaq(0xA, 0x24, 0x6A, 0x70, 1.0f));
            handleY = y + (s32)((f32)self->window->height * (f32)self->window->top / (f32)self->window->items.size()) + 2;
            handleHeight = (s32)((f32)self->window->height * (f32)self->window->rows / (f32)self->window->items.size()) - 4;
            packet = debugMenu_drawBox(packet, barX + 2, handleY, 16, handleHeight, gs_packRgbaq(0xD4, 0xC8, 0xC8, 0x80, 1.0f),
                                       gs_packRgbaq(0x3C, 0x3C, 0x3C, 0x80, 1.0f));
        }

        DebugText_setDepth(debugText_get(), -14);
        for (s32 i = 0; i < self->window->rows; i++) {
            s32 index = i + self->window->top;
            const s32 margin[2] = { 2, 4 };
            DebugText_setColor(debugText_get(), 0x80000000);
            DebugMenuItem *item = self->window->items[index];
            DebugText_moveTo(debugText_get(), x + margin[0], y + margin[1] + i * ROW_HEIGHT);
            const char *label = item->getLabel();
            DebugText_print(debugText_get(), "%s", label);
            const char *value = item->getValue(debugMenu_valueText);
            if (value) {
                s32 valueWidth = DebugText_getWidth(value);
                if (valueWidth) {
                    const s32 valueMargin[2] = { -2, 4 };
                    DebugText_moveTo(debugText_get(), x + width - valueWidth + valueMargin[0], y + valueMargin[1] + i * ROW_HEIGHT);
                    DebugText_print(debugText_get(), "%s", value);
                }
            }
        }
    }
    RenderContext_endPacket(view, packet);
}

/* The larger number, without a jump.
 * matching device: no form in C gives the instruction pmaxw, nor the one that takes the lowest word of its result. */
static inline s32 larger(s32 a, s32 b)
{
    typedef s32 Words __attribute__((vector_size(16)));
    Words both;
    s32 result;
    asm("pmaxw %0,%1,%2" : "=r"(both) : "r"(a), "0"(b));
    asm("sll %0,%1,0" : "=&r"(result) : "r"(both));
    return result;
}

/*
 * One entry up. The list moves instead of the cursor when the cursor comes near the upper border (a fifth of the rows, at
 * least 3). From the first entry it goes to the last. True when it arrives at the first entry and when it jumps to the last:
 * there "half a window up" stops, and the delay of the button begins again.
 */
bool DebugMenuState_moveUp(DebugMenuState *self)
{
    DebugMenuWindow *window = self->window;
    bool atEnd = false;
    s32 rows = window->rows;
    s32 cursor = window->cursor;
    s32 border = larger(3, (s32)(rows * 0.2f));

    cursor--;
    if (cursor < border) {
        if (window->top == 0) {
            if (cursor < 0) {
                cursor = rows - 1;
                window->top = window->items.size() - rows;
                ButtonTimes_restart(&self->buttons);
                atEnd = true;
            } else if (cursor == 0) {
                ButtonTimes_restart(&self->buttons);
                atEnd = true;
            }
        } else {
            window->top--;
            cursor++;
        }
    }
    self->window->cursor = cursor;
    return atEnd;
}

/* The same downwards. */
bool DebugMenuState_moveDown(DebugMenuState *self)
{
    DebugMenuWindow *window = self->window;
    bool atEnd = false;
    s32 rows = window->rows;
    s32 cursor = window->cursor;
    s32 border = larger(3, (s32)(rows * 0.2f));

    cursor++;
    if (rows - border - 1 < cursor) {
        if (window->top == window->items.size() - rows) {
            if (rows - 1 < cursor) {
                window->top = 0;
                cursor = 0;
                ButtonTimes_restart(&self->buttons);
                atEnd = true;
            } else if (cursor == rows - 1) {
                ButtonTimes_restart(&self->buttons);
                atEnd = true;
            }
        } else {
            window->top++;
            cursor--;
        }
    }
    self->window->cursor = cursor;
    return atEnd;
}

/*
 * Carries out what the buttons say (see the header of the menu). Choosing an entry can open or close windows, so the window is
 * asked for again after it.
 */
void DebugMenuState_update(DebugMenuState *self)
{
    if (self->window == 0)
        return;
    ButtonTimes_update(&self->buttons);

    if (ButtonTimes_isPressed(&self->buttons, BUTTON_TRIANGLE) && !self->window->isNew) {
        if (DebugText_getWidth(self->window->title)) {
            if (!self->folded) {
                self->hidden = false;
                self->folded = true;
            } else if (!self->hidden) {
                self->hidden = true;
            } else {
                self->hidden = false;
                self->folded = false;
            }
        } else {
            self->hidden = !self->hidden;
        }
    }
    if (self->folded == true || self->hidden == true)
        return;

    if (ButtonTimes_isPressedOrRepeats(&self->buttons, BUTTON_UP, REPEAT_DELAY, 3))
        DebugMenuState_moveUp(self);
    else if (ButtonTimes_isPressedOrRepeats(&self->buttons, BUTTON_DOWN, REPEAT_DELAY, 3))
        DebugMenuState_moveDown(self);
    if (!ButtonTimes_isHeld(&self->buttons, BUTTON_R1) || !ButtonTimes_isHeld(&self->buttons, BUTTON_R2)) {
        if (ButtonTimes_isPressedOrRepeats(&self->buttons, BUTTON_R2, REPEAT_DELAY, 3)) {
            for (s32 i = 0; i < self->window->rows / 2; i++) {
                if (DebugMenuState_moveDown(self))
                    break;
            }
        } else if (ButtonTimes_isPressedOrRepeats(&self->buttons, BUTTON_R1, REPEAT_DELAY, 3)) {
            for (s32 i = 0; i < self->window->rows / 2; i++) {
                if (DebugMenuState_moveUp(self))
                    break;
            }
        }
    }

    s32 steps = 1;
    DebugMenuItem *item = self->window->selected();
    if (ButtonTimes_isHeld(&self->buttons, BUTTON_L1))
        steps = 10;
    if (ButtonTimes_isHeld(&self->buttons, BUTTON_L2))
        steps *= 100;
    if (ButtonTimes_get(&self->buttons, BUTTON_LEFT) > 60 || ButtonTimes_get(&self->buttons, BUTTON_RIGHT) > 60)
        steps *= 5;
    if (ButtonTimes_isPressedOrRepeats(&self->buttons, BUTTON_LEFT, REPEAT_DELAY, 2)) {
        for (s32 i = 0; i < steps; i++)
            item->decrease();
    }
    if (ButtonTimes_isPressedOrRepeats(&self->buttons, BUTTON_RIGHT, REPEAT_DELAY, 2)) {
        for (s32 i = 0; i < steps; i++)
            item->increase();
    }

    if (MenuKeys_get(&menuKeys[0], 0) == MENU_CHOOSE || MenuKeys_get(&menuKeys[1], 0) == MENU_CHOOSE) {
        if (self->window != 0 && !self->window->isNew)
            item->choose();
    }
    if (self->window)
        self->window->selected()->update();
    if (self->window)
        self->window->isNew = false;
    if (ButtonTimes_isPressed(&self->buttons, BUTTON_SQUARE)) {
        DebugMenuState_closeWindow(self);
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

void DebugMenuState_reset(DebugMenuState *self)
{
}

bool DebugMenuState_open(DebugMenuState *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items)
{
    bool opened = false;
    if (self->first == 0) {
        DebugMenuWindow *window = new DebugMenuWindow(*items);
        self->window = window;
        self->first = window;
        self->height = 0;
        window->below = 0;
        self->onClose = 0;
        window->y = y;
        window->width = width;
        window->height = height;
        window->x = x;
        self->window->onClose = 0;
        self->folded = false;
        self->hidden = false;
        DebugMenuState_fitRows(self);
        opened = true;
    }
    return opened;
}

void DebugMenuState_push(DebugMenuState *self, s32 x, s32 y, s32 width, s32 height, DebugMenuItems *items)
{
    DebugMenuWindow *below = self->window;
    DebugMenuWindow *window = new DebugMenuWindow(*items);
    self->window = window;
    self->height = 0;
    window->below = below;
    window->y = y;
    window->width = width;
    window->height = height;
    window->x = x;
    self->folded = false;
    self->hidden = false;
    self->window->onClose = 0;
    DebugMenuState_fitRows(self);
}

void DebugMenuState_setTitle(DebugMenuState *self, const char *title)
{
    strcpy(self->window->title, title);
}

/* The window keeps its size and its cursor. */
void DebugMenuState_replaceItems(DebugMenuState *self, DebugMenuItems source)
{
    std::vector<DebugMenuItem *> &items = self->window->items;
    std::for_each(items.begin(), items.end(), DeleteItem());
    copyItems(items, source);
}

void DebugMenuState_onClose(DebugMenuState *self, DebugMenuAction *action)
{
    delete self->onClose;
    self->onClose = action->clone();
}

void DebugMenuState_onWindowClose(DebugMenuState *self, DebugMenuAction *action)
{
    delete self->window->onClose;
    self->window->onClose = action->clone();
    self->folded = false;
    self->hidden = false;
    self->height = 0;
}

/*
 * By SQUARE or by a call. The action is taken out of the window before it runs, because it may close windows itself. Does
 * nothing if the first window was opened with DebugMenuState_push.
 */
void DebugMenuState_closeWindow(DebugMenuState *self)
{
    if (self->first) {
        DebugMenuAction *action = self->window->onClose;
        if (action) {
            self->window->onClose = 0;
            action->run();
            delete action;
        }
        self->folded = false;
        self->hidden = false;
        if (self->first) {
            DebugMenuWindow *window = self->window;
            if (window == self->first) {
                DebugMenuState_close(self);
            } else {
                self->window = window->below;
                delete window;
            }
        }
    }
}

/* Makes the height of a new window fit its entries, and puts the cursor on the first one. */
void DebugMenuState_fitRows(DebugMenuState *self)
{
    DebugMenuWindow *window = self->window;
    s32 count = window->items.size();
    s32 needed = count * ROW_HEIGHT;
    if (needed < window->height) {
        window->height = needed + 3;
        window->rows = count;
    } else {
        window->rows = window->height / ROW_HEIGHT;
        window->height = window->height / ROW_HEIGHT * ROW_HEIGHT + 3;
    }
    window->cursor = 0;
    window->top = 0;
}

void DebugMenuState_setHidden(DebugMenuState *self, s32 hidden)
{
    /* matching device: as a byte, without making it 0 or 1 first. */
    *(u8 *)&self->hidden = hidden;
}

void DebugMenuState_close(DebugMenuState *self)
{
    if (self->window) {
        DebugMenuAction *action = self->onClose;
        if (action) {
            self->onClose = 0;
            action->run();
            delete action;
        }
        if (self->window)
            DebugMenuState_deleteWindows(&debugMenu_state);
    }
}

bool DebugMenuState_isOpen(DebugMenuState *self)
{
    return self->window != 0;
}

void DebugMenuState_deleteWindows(DebugMenuState *self)
{
    while (self->window) {
        DebugMenuWindow *below = self->window->below;
        delete self->window;
        self->window = below;
    }
    self->window = 0;
    self->first = 0;
}

/* An entry that fits into the first window full gets the cursor in its own row, a later one in the last row. */
bool DebugMenuState_select(DebugMenuState *self, s32 index)
{
    bool found = false;
    if (DebugMenuState_isOpen(self)) {
        DebugMenuWindow *window = self->window;
        if (index < (s32)window->items.size()) {
            s32 rows = window->rows;
            if (index >= rows) {
                window->cursor = rows - 1;
                window->top = index - rows + 1;
            } else {
                window->cursor = index;
                window->top = 0;
            }
            found = true;
        }
    }
    return found;
}

s32 DebugMenuState_getSelected(DebugMenuState *self)
{
    if (!DebugMenuState_isOpen(self))
        return -1;
    return self->window->cursor + self->window->top;
}

const char *DebugMenuState_getSelectedLabel(DebugMenuState *self)
{
    if (!DebugMenuState_isOpen(self))
        return 0;
    DebugMenuWindow *window = self->window;
    return window->items[DebugMenuState_getSelected(self)]->getLabel();
}

}

DebugText::DebugText()
{
}

extern "C" {

DebugText *debugText_get()
{
    static DebugText text;
    return &text;
}

void DebugText_setColor(DebugText *self, s32 color)
{
}

void DebugText_moveTo(DebugText *self, s32 x, s32 y)
{
}

void DebugText_setDepth(DebugText *self, s32 depth)
{
}

void DebugText_print(DebugText *self, ...)
{
}

/* Empty in the finished game and never called; it stands among the functions of the debug text. */
/* Nobody calls it. */
void DebugText_doNothing()
{
}

void DebugText_draw(DebugText *self, void *view)
{
}

s32 DebugText_getWidth(const char *text)
{
    return 1;
}

/*
 * The next six belonged to something that is not in the finished game; what it was cannot be seen any more. Nobody calls the
 * first three.
 */
s32 errorReports_returnValue(s32 value)
{
    return value;
}

/* Always 1; probably the rest of the error reporting that was taken out of the finished game. Nobody calls it. */
s32 errorReports_returnTrueFirst()
{
    return 1;
}

/* Always 1; probably the rest of the error reporting that was taken out of the finished game. Nobody calls it. */
s32 errorReports_returnTrueSecond()
{
    return 1;
}

/* game_startSystems, the start of the program, calls it if the program was not started from the debugger (see StartSource in
 * region.h). The text is the name of the device it was started from and the time when it was built. */
s32 errorReports_setProgramInfo(bool fromDisc, const char *text)
{
    return 1;
}

/* The same function calls it later, if there is a link to a development computer as well. */
s32 errorReports_onConsoleLink()
{
    return 1;
}

/* iop_start calls it when the disc is ready: where the file debug.sdb begins on it, 0 if there is none. */
void errorReports_setSymbolSector(s32 sector)
{
}

/* The folder in which fileSystem_moveErrorReports looks for files whose names begin with "error_r", to move them into the file system of
 * the game. */
const char *errorFiles_getFolder()
{
    return D_006CD338;
}

}

DebugMenuItems::DebugMenuItems()
{
    items = new OwnedItems;
}

DebugMenuItems::~DebugMenuItems()
{
    delete items;
}

extern "C" {

void DebugMenuItems_add(DebugMenuItems *self, DebugMenuItem *item)
{
    std::vector<DebugMenuItem *> *items = self->items;
    DebugMenuItem *copy = item->clone();
    items->push_back(copy);
}

DebugMenuItem *DebugMenuItems_get(const DebugMenuItems *self, s32 index)
{
    return (*self->items)[index];
}

s32 DebugMenuItems_count(const DebugMenuItems *self)
{
    return self->items->size();
}

/* The virtual functions of DebugMenuText. */

void DebugMenuText_delete(DebugMenuText *self)
{
    self->functions = DebugMenuItem_vtable;
    delete self;
}

void DebugMenuText_destruct(DebugMenuText *self)
{
    self->functions = DebugMenuItem_vtable;
}

const char *DebugMenuText_getValue(DebugMenuText *self, char *buffer)
{
    return self->text;
}

/* The copy has no label. */
DebugMenuText *DebugMenuText_clone(DebugMenuText *self)
{
    DebugMenuText *copy = new DebugMenuText;
    copy->label = D_006CD3D8;
    copy->functions = DebugMenuText_vtable;
    strcpy(copy->text, self->text);
    return copy;
}

s32 DebugMenuText_isEnabled(DebugMenuText *self)
{
    return 0;
}

}
