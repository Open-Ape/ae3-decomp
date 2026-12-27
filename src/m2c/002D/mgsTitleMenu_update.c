#include "common.h"
#include "m2c_macros.h"

s32 screenFade_isBusy();
M2C_UNK screenFade_fromBlack(f32);
M2C_UNK mgsHintScreen_open();
M2C_UNK mgsHintScreen_close();
s32 mgsHintScreen_isClosed();
M2C_UNK mgsSaveScreen_open();
M2C_UNK mgsSaveScreen_close();
s32 mgsSaveScreen_isClosed();
M2C_UNK mgsSpecialScreen_open();
M2C_UNK mgsSpecialScreen_close();
s32 mgsSpecialScreen_isClosed();
s32 mgsTitleMenu_openBorder();
M2C_UNK mgsTitleMenu_drawBorder();
M2C_UNK mgsTitleMenu_setBorderFrame();
M2C_UNK mgsTitleMenu_setLinesFrame();
s32 mgsTitleMenu_openLines();
s32 mgsTitleMenu_closeLines();
M2C_UNK mgsTitleMenu_drawLines();
M2C_UNK mgsTitleMenu_resetCursor();
M2C_UNK mgsTitleMenu_drawCursor();
M2C_UNK mgsTitleMenu_resetDifficulties();
s32 mgsTitleMenu_openDifficulties();
M2C_UNK mgsTitleMenu_drawDifficulties();
s32 mgsTitleMenu_openAnswers();
M2C_UNK mgsTitleMenu_drawAnswers();
void mgsTitleMenu_chooseLine(void *);
void mgsTitleMenu_chooseDifficulty(void *);
void mgsTitleMenu_chooseAnswer(void *);
M2C_UNK mgsTitleMenu_stopMusic();
M2C_UNK mgsTitleMenu_startMusic();
M2C_UNK MGSTitleScene_requestNewGame();
M2C_UNK MGSTitleScene_requestExit();
M2C_UNK Layout_setFlags();

/* Runs the menu of the Mesal Gear Solid title in each frame: opening, choices, waiting for the screens opened from it,
 * and the final fades. */
void mgsTitleMenu_update(void *arg0) {
    s32 var_v0;
    u16 temp_t6;
    s32 var_t7;
    void *temp_s1;

    temp_t6 = M2C_FIELD(arg0, u16 *, 0x1CC);
    switch (temp_t6) {
    case 0:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        var_v0 = mgsTitleMenu_openBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
block_3:
        if (var_v0 != 0) {
block_4:
block_5:
            var_t7 = M2C_FIELD(arg0, u16 *, 0x1CC);
increment:
            var_t7 += 1;
block_6:
            M2C_FIELD(arg0, u16 *, 0x1CC) = var_t7;
        }
        /* fallthrough */
    default:
        return;
    case 1:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (mgsTitleMenu_openLines(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50) != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            if (M2C_FIELD(arg0, s32 *, 0x1D0) != 0) {
                M2C_FIELD(arg0, u16 *, 0x1CC) = 4U;
                mgsTitleMenu_resetDifficulties(M2C_FIELD(arg0, s32 *, 0x1C4), arg0 + 0x110);
                M2C_FIELD(arg0, s32 *, 0x1D4) = 0;
            }
        }
        break;
    case 2:
        mgsTitleMenu_chooseLine(arg0);
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        mgsTitleMenu_drawLines(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        mgsTitleMenu_drawCursor(M2C_FIELD(arg0, s32 *, 0x1C0), arg0 + 0xC0, M2C_FIELD(arg0, s32 *, 0x1D4));
        return;
    case 3:
        temp_s1 = arg0 + 0x50;
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (mgsTitleMenu_closeLines(M2C_FIELD(arg0, s32 *, 0x1BC), temp_s1) != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) M2C_FIELD(arg0, u16 *, 0x1CE);
            mgsTitleMenu_setLinesFrame(M2C_FIELD(arg0, s32 *, 0x1BC), temp_s1, 0);
            mgsTitleMenu_resetCursor(M2C_FIELD(arg0, s32 *, 0x1C0), arg0 + 0xC0, M2C_FIELD(arg0, s32 *, 0x1D4), 0);
            return;
        }
        break;
    case 4:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        mgsTitleMenu_drawLines(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        var_v0 = mgsTitleMenu_openDifficulties(M2C_FIELD(arg0, s32 *, 0x1C4), arg0 + 0x110);
        goto block_3;
    case 5:
        mgsTitleMenu_chooseDifficulty(arg0);
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        mgsTitleMenu_drawLines(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        mgsTitleMenu_drawDifficulties(M2C_FIELD(arg0, s32 *, 0x1C4), arg0 + 0x110, M2C_FIELD(arg0, s32 *, 0x1D4));
        return;
    case 6:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (screenFade_isBusy() == 0) {
            mgsTitleMenu_stopMusic();
            mgsSaveScreen_open();
            var_t7 = M2C_FIELD(arg0, u16 *, 0x1CC);
            /* Retain this read before resetting the adjacent control field. */
            __asm__("" : : "r"(var_t7));
            M2C_FIELD(arg0, s32 *, 0x1D0) = 0;
            goto increment;
        }
        break;
    case 7:
        if (mgsSaveScreen_isClosed() != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CE) = 1U;
            mgsTitleMenu_setBorderFrame(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20, 0);
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            screenFade_fromBlack(0.3f);
            mgsSaveScreen_close();
            mgsTitleMenu_startMusic();
            return;
        }
        break;
    case 9:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (screenFade_isBusy() == 0) {
            mgsHintScreen_open();
            goto block_4;
        }
        break;
    case 10:
        if (mgsHintScreen_isClosed() != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CE) = 1U;
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            mgsTitleMenu_setBorderFrame(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20, 0);
            screenFade_fromBlack(0.3f);
            mgsHintScreen_close();
            return;
        }
        break;
    case 12:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (screenFade_isBusy() == 0) {
            mgsSpecialScreen_open();
            goto block_4;
        }
        break;
    case 13:
        if (mgsSpecialScreen_isClosed() != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CE) = 1U;
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            mgsTitleMenu_setBorderFrame(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20, 0);
            screenFade_fromBlack(0.3f);
            mgsSpecialScreen_close();
            return;
        }
        break;
    case 8:
    case 11:
    case 14:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (screenFade_isBusy() == 0) {
            var_t7 = M2C_FIELD(arg0, u16 *, 0x1CE);
            goto block_6;
        }
        break;
    case 15:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        mgsTitleMenu_drawLines(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        var_v0 = mgsTitleMenu_openAnswers(M2C_FIELD(arg0, s32 *, 0x1C8), arg0 + 0x150);
        goto block_3;
    case 16:
        mgsTitleMenu_chooseAnswer(arg0);
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        mgsTitleMenu_drawLines(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        mgsTitleMenu_drawAnswers(M2C_FIELD(arg0, s32 *, 0x1C8), arg0 + 0x150, M2C_FIELD(arg0, s32 *, 0x1D4));
        return;
    case 17:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (screenFade_isBusy() == 0) {
            MGSTitleScene_requestNewGame();
            var_t7 = -1;
            goto block_6;
        }
        break;
    case 18:
        Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        mgsTitleMenu_drawBorder(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (screenFade_isBusy() == 0) {
            MGSTitleScene_requestExit();
            var_t7 = -1;
            goto block_6;
        }
        break;
    }
}
