#include "common.h"

struct Name {
    u128 lo, hi;
};

struct Pad;

struct Menu {
    u8 pad0[0x20];
    u8 header[0x30];
    u8 panel[0xA0];
    u8 list[0x60];
    u8 tail[0x34];
    void *headerUi; /* 184 */
    void *layerUi;
    void *panelUi;
    void *listUi;
    void *tailUi;
    s16 state; /* 198 */
    s16 nextState;
    s32 offset;
    s32 selected;
    s32 unk1A4;
    s32 mode; /* 1A8 */
    s32 count;
};

extern "C" {
s32 sprintf(char *out, const char *format, ...);
Name Octaword_fromText(const char *text);
s32 func_00362178(const Name &name);
/* matching device: the definition returns this value as a pointer. */
s32 func_0038AA78(Pad *pad, s32 mode);
void func_0038D9CC(void *ui, s32 flags);
s32 func_0026CC60();
void func_0026CD6C(f32 time);
void func_002C0C24(void *ui, void *panel, s32 selected);
s32 func_002C0C7C(void *ui, void *panel, s32 offset, s32 count);
s32 func_002C0E40(void *ui, void *panel, s32 offset, s32 count);
s32 func_002C1004(void *ui, void *panel, s32 offset, s32 count);
s32 func_002C10E8(void *ui, void *header);
/* matching device: called with the header too; the definition only uses the first argument. */
s32 func_002C117C(void *ui, void *header);
/* matching device: called with a fourth argument that the definition does not use. */
void func_002C11C8(void *ui, void *list, s32 selected, s32 flags);
s32 func_002C11D8(void *ui, void *list, s32 selected);
void func_002C1294(void *ui, void *tail);
void func_002C12F4(Menu *menu);
void func_002CF14C(const Name &name, s32 loop);
void func_002CF1FC();
s32 func_002CF258();
void func_002D98F8();
void func_002D9944();
void func_002EB250();
void func_002EB2E4();
extern Pad D_00699D38;
}

extern "C" void func_002C14AC(Menu *menu)
{
    if (menu->state < 0)
        return;
    switch ((u16)menu->state) {
    case 0:
        func_0038D9CC(menu->layerUi, 8);
        if (func_002C10E8(menu->headerUi, menu->header)) {
            menu->state++;
            func_002C0C24(menu->panelUi, menu->panel, 0);
            func_002C11C8(menu->listUi, menu->list, menu->selected, 0);
        }
        break;
    case 1:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        if (func_002C0C7C(menu->panelUi, menu->panel, menu->offset, menu->count))
            menu->state++;
        break;
    case 2:
        func_002C12F4(menu);
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        func_002C1004(menu->panelUi, menu->panel, menu->offset, menu->count);
        func_002C11D8(menu->listUi, menu->list, menu->selected);
        break;
    case 3:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        if (func_002C0E40(menu->panelUi, menu->panel, menu->offset, menu->count)) {
            menu->state = menu->nextState;
            func_002C0C24(menu->panelUi, menu->panel, 0);
            func_002C11C8(menu->listUi, menu->list, menu->selected, 0);
        }
        break;
    case 4:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        if (!func_0026CC60()) {
            if (menu->mode == 0)
                func_002D98F8();
            else if (menu->mode == 2)
                func_002EB250();
            char text[16];
            sprintf(text, "mgs_h%02d", (menu->selected + menu->offset) % 18);
            func_002CF14C(Octaword_fromText(text), 1);
            menu->state++;
        }
        break;
    case 5:
        if (func_002CF258()) {
            menu->state++;
            menu->nextState = 1;
            func_0026CD6C(0.3f);
            func_002CF1FC();
        }
        break;
    case 6:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        if (!func_0026CC60()) {
            menu->state = menu->nextState;
            if (menu->mode == 0)
                func_002D9944();
            else if (menu->mode == 2)
                func_002EB2E4();
        }
        break;
    case 7:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        menu->state++;
        break;
    case 8:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        func_002C1294(menu->tailUi, menu->tail);
        if (func_0038AA78(&D_00699D38, 0) == 5 || func_0038AA78(&D_00699D38, 0) == 6) {
            menu->nextState = 1;
            menu->state++;
            func_00362178(Octaword_fromText("MGS_cansel"));
        }
        break;
    case 9:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        menu->state = menu->nextState;
        break;
    case 10:
        func_002C117C(menu->headerUi, menu->header);
        func_0038D9CC(menu->layerUi, 8);
        if (!func_0026CC60())
            menu->state = -1;
        break;
    }
}
