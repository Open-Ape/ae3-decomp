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
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_002CF2F8(Menu *);
s32 func_002D0E28(void *, void *);
/* matching device: called with the cursor too; the definition only uses the first argument. */
s32 func_002D0EBC(void *, void *);
/* matching device: called with a fourth argument that the definition does not use. */
void func_002D0F08(void *, void *, s32, s32);
s32 func_002D0F18(void *, void *, s32);
void func_002D0FD4(void *, void *, s32);
s32 func_002D1074(void *, void *);
s32 func_002D1164(void *, void *, Menu *);
void func_002D1648(void *, void *, Menu *);
void func_002D18EC(void *, void *);
s32 func_002D1924(void *, void *);
void func_002D1A08(void *, void *, s32);
void func_002D1AF4(Menu *);
void func_002D98DC(void);
void func_002EB414(void);
void func_0038D9CC(void *, s32);
void func_002D1C5C(Menu *menu);
}

void func_002D1C5C(Menu *menu)
{
    if ((s16)menu->state < 0)
        return;
    switch (menu->state) {
    case 0:
        func_0038D9CC(menu->backUi, 8);
        if (func_002D0E28(menu->cursorUi, menu->cursor)) {
            func_002D0FD4(menu->recordUi, menu->records, 0);
            func_002D0F08(menu->buttonUi, menu->buttons, menu->selected, 0);
            menu->state++;
        }
        break;
    case 1:
        func_0038D9CC(menu->backUi, 8);
        func_002D0EBC(menu->cursorUi, menu->cursor);
        if (func_002D1074(menu->recordUi, menu->records))
            menu->state++;
        break;
    case 2:
        func_0038D9CC(menu->backUi, 8);
        func_002D0EBC(menu->cursorUi, menu->cursor);
        func_002D1648(menu->recordUi, menu->records, menu);
        func_002D0F18(menu->buttonUi, menu->buttons, menu->selected);
        func_002CF2F8(menu);
        if (menu->flags & 0x10) {
            func_002D18EC(menu->selectorUi, menu->selector);
            menu->flags &= ~0x10;
        } else if (menu->flags & 8) {
            if (func_002D1924(menu->selectorUi, menu->selector))
                menu->flags &= ~8;
        } else if (menu->flags & 4) {
            func_002D1A08(menu->selectorUi, menu->selector, menu->row);
        }
        if (menu->bits.isOpen())
            func_002D1AF4(menu);
        if (menu->flags & 0x1000) {
            menu->next = 5;
            menu->state++;
            func_0026CCF0(0.3f);
        } else if (menu->flags & 0x2000) {
            if (menu->flags & 0x8000) {
                menu->next = 4;
                func_0026CCF0(1.0f);
            } else {
                func_002D98DC();
                menu->next = 5;
                func_0026CCF0(0.3f);
            }
            menu->state++;
        }
        break;
    case 3:
        func_0038D9CC(menu->backUi, 8);
        func_002D0EBC(menu->cursorUi, menu->cursor);
        if (func_002D1164(menu->recordUi, menu->records, menu)) {
            func_002D0F08(menu->buttonUi, menu->buttons, menu->selected, 0);
            menu->state = menu->next;
        }
        break;
    case 4:
        func_0038D9CC(menu->backUi, 8);
        func_002D0EBC(menu->cursorUi, menu->cursor);
        if (!func_0026CC60())
            func_002EB414();
        break;
    case 5:
        func_0038D9CC(menu->backUi, 8);
        func_002D0EBC(menu->cursorUi, menu->cursor);
        if (!func_0026CC60())
            menu->state = 0xFFFF;
        break;
    }
}
