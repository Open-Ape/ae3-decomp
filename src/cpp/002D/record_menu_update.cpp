#include "common.h"

struct MenuFlags {
    u8 locked : 1;
    bool isOpen() const { return !locked; }
};

struct Menu {
    u8 pad0[0x20];
    u8 cursor[0x30];
    u8 buttons[0x50];
    u8 records[0x440];
    u8 selector[0x68];
    void *cursorUi;
    void *backUi;
    void *buttonUi;
    void *recordUi;
    void *selectorUi;
    u8 pad55C[4];
    s32 selected;
    u16 state;
    u16 next;
    s32 mode;
    union {
        s32 flags;
        MenuFlags bits;
    };
    u8 pad570[0x9C];
    s32 row;
};

extern "C" {
s32 screenFade_isBusy(void);
void screenFade_toBlack(f32);
void mgsSaveScreen_updateCard(Menu *);
s32 mgsSaveScreen_openBorder(void *, void *);
/* matching device: called with the cursor too; the definition only uses the first argument. */
s32 mgsSaveScreen_drawBorder(void *, void *);
/* matching device: called with a fourth argument that the definition does not use. */
void mgsSaveScreen_resetCursor(void *, void *, s32, s32);
s32 mgsSaveScreen_drawCursor(void *, void *, s32);
void mgsSaveScreen_setListFrame(void *, void *, s32);
s32 mgsSaveScreen_openList(void *, void *);
s32 mgsSaveScreen_closeList(void *, void *, Menu *);
void mgsSaveScreen_drawList(void *, void *, Menu *);
void mgsSaveScreen_resetAnswers(void *, void *);
s32 mgsSaveScreen_openAnswers(void *, void *);
void mgsSaveScreen_drawAnswers(void *, void *, s32);
void mgsSaveScreen_chooseFile(Menu *);
void mgsTitleMenu_askDifficulty(void);
void MGSTitleScene_requestContinue(void);
void Layout_setFlags(void *, s32);
void mgsSaveScreen_update(Menu *menu);
}

/* Runs the screen for one frame: opens the bars and the list, lets the player choose a file, closes the list and fades
 * out. */
void mgsSaveScreen_update(Menu *menu)
{
    if ((s16)menu->state < 0)
        return;
    switch (menu->state) {
    case 0:
        Layout_setFlags(menu->backUi, 8);
        if (mgsSaveScreen_openBorder(menu->cursorUi, menu->cursor)) {
            mgsSaveScreen_setListFrame(menu->recordUi, menu->records, 0);
            mgsSaveScreen_resetCursor(menu->buttonUi, menu->buttons, menu->selected, 0);
            menu->state++;
        }
        break;
    case 1:
        Layout_setFlags(menu->backUi, 8);
        mgsSaveScreen_drawBorder(menu->cursorUi, menu->cursor);
        if (mgsSaveScreen_openList(menu->recordUi, menu->records))
            menu->state++;
        break;
    case 2:
        Layout_setFlags(menu->backUi, 8);
        mgsSaveScreen_drawBorder(menu->cursorUi, menu->cursor);
        mgsSaveScreen_drawList(menu->recordUi, menu->records, menu);
        mgsSaveScreen_drawCursor(menu->buttonUi, menu->buttons, menu->selected);
        mgsSaveScreen_updateCard(menu);
        if (menu->flags & 0x10) {
            mgsSaveScreen_resetAnswers(menu->selectorUi, menu->selector);
            menu->flags &= ~0x10;
        } else if (menu->flags & 8) {
            if (mgsSaveScreen_openAnswers(menu->selectorUi, menu->selector))
                menu->flags &= ~8;
        } else if (menu->flags & 4) {
            mgsSaveScreen_drawAnswers(menu->selectorUi, menu->selector, menu->row);
        }
        if (menu->bits.isOpen())
            mgsSaveScreen_chooseFile(menu);
        if (menu->flags & 0x1000) {
            menu->next = 5;
            menu->state++;
            screenFade_toBlack(0.3f);
        } else if (menu->flags & 0x2000) {
            if (menu->flags & 0x8000) {
                menu->next = 4;
                screenFade_toBlack(1.0f);
            } else {
                mgsTitleMenu_askDifficulty();
                menu->next = 5;
                screenFade_toBlack(0.3f);
            }
            menu->state++;
        }
        break;
    case 3:
        Layout_setFlags(menu->backUi, 8);
        mgsSaveScreen_drawBorder(menu->cursorUi, menu->cursor);
        if (mgsSaveScreen_closeList(menu->recordUi, menu->records, menu)) {
            mgsSaveScreen_resetCursor(menu->buttonUi, menu->buttons, menu->selected, 0);
            menu->state = menu->next;
        }
        break;
    case 4:
        Layout_setFlags(menu->backUi, 8);
        mgsSaveScreen_drawBorder(menu->cursorUi, menu->cursor);
        if (!screenFade_isBusy())
            MGSTitleScene_requestContinue();
        break;
    case 5:
        Layout_setFlags(menu->backUi, 8);
        mgsSaveScreen_drawBorder(menu->cursorUi, menu->cursor);
        if (!screenFade_isBusy())
            menu->state = 0xFFFF;
        break;
    }
}
