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
s32 sound_play(const Name &name);
/* matching device: the definition returns this value as a pointer. */
s32 MenuKeys_get(Pad *pad, s32 mode);
void Layout_setFlags(void *ui, s32 flags);
s32 screenFade_isBusy();
void screenFade_fromBlack(f32 time);
void mgsHintScreen_setListFrame(void *ui, void *panel, s32 selected);
s32 mgsHintScreen_openList(void *ui, void *panel, s32 offset, s32 count);
s32 mgsHintScreen_closeList(void *ui, void *panel, s32 offset, s32 count);
s32 mgsHintScreen_drawList(void *ui, void *panel, s32 offset, s32 count);
s32 mgsHintScreen_openBorder(void *ui, void *header);
/* matching device: called with the header too; the definition only uses the first argument. */
s32 mgsHintScreen_drawBorder(void *ui, void *header);
/* matching device: called with a fourth argument that the definition does not use. */
void mgsHintScreen_resetCursor(void *ui, void *list, s32 selected, s32 flags);
s32 mgsHintScreen_drawCursor(void *ui, void *list, s32 selected);
void mgsHintScreen_drawControls(void *ui, void *tail);
void mgsHintScreen_chooseHint(Menu *menu);
void mgsCodecScreen_startCall(const Name &name, s32 loop);
void mgsCodecScreen_endCall();
s32 mgsCodecScreen_isFinished();
void mgsTitleMenu_stopMusic();
void mgsTitleMenu_startMusic();
void mgsStage_stopMusic();
void mgsStage_startMusic();
extern Pad menuKeys;
}

/* Runs the hint screen for one frame: list, controls page, the radio talk of a hint and the way back. */
extern "C" void mgsHintScreen_update(Menu *menu)
{
    if (menu->state < 0)
        return;
    switch ((u16)menu->state) {
    case 0:
        Layout_setFlags(menu->layerUi, 8);
        if (mgsHintScreen_openBorder(menu->headerUi, menu->header)) {
            menu->state++;
            mgsHintScreen_setListFrame(menu->panelUi, menu->panel, 0);
            mgsHintScreen_resetCursor(menu->listUi, menu->list, menu->selected, 0);
        }
        break;
    case 1:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        if (mgsHintScreen_openList(menu->panelUi, menu->panel, menu->offset, menu->count))
            menu->state++;
        break;
    case 2:
        mgsHintScreen_chooseHint(menu);
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        mgsHintScreen_drawList(menu->panelUi, menu->panel, menu->offset, menu->count);
        mgsHintScreen_drawCursor(menu->listUi, menu->list, menu->selected);
        break;
    case 3:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        if (mgsHintScreen_closeList(menu->panelUi, menu->panel, menu->offset, menu->count)) {
            menu->state = menu->nextState;
            mgsHintScreen_setListFrame(menu->panelUi, menu->panel, 0);
            mgsHintScreen_resetCursor(menu->listUi, menu->list, menu->selected, 0);
        }
        break;
    case 4:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        if (!screenFade_isBusy()) {
            if (menu->mode == 0)
                mgsTitleMenu_stopMusic();
            else if (menu->mode == 2)
                mgsStage_stopMusic();
            char text[16];
            sprintf(text, "mgs_h%02d", (menu->selected + menu->offset) % 18);
            mgsCodecScreen_startCall(Octaword_fromText(text), 1);
            menu->state++;
        }
        break;
    case 5:
        if (mgsCodecScreen_isFinished()) {
            menu->state++;
            menu->nextState = 1;
            screenFade_fromBlack(0.3f);
            mgsCodecScreen_endCall();
        }
        break;
    case 6:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        if (!screenFade_isBusy()) {
            menu->state = menu->nextState;
            if (menu->mode == 0)
                mgsTitleMenu_startMusic();
            else if (menu->mode == 2)
                mgsStage_startMusic();
        }
        break;
    case 7:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        menu->state++;
        break;
    case 8:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        mgsHintScreen_drawControls(menu->tailUi, menu->tail);
        if (MenuKeys_get(&menuKeys, 0) == 5 || MenuKeys_get(&menuKeys, 0) == 6) {
            menu->nextState = 1;
            menu->state++;
            sound_play(Octaword_fromText("MGS_cansel"));
        }
        break;
    case 9:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        menu->state = menu->nextState;
        break;
    case 10:
        mgsHintScreen_drawBorder(menu->headerUi, menu->header);
        Layout_setFlags(menu->layerUi, 8);
        if (!screenFade_isBusy())
            menu->state = -1;
        break;
    }
}
