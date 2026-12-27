#include "common.h"
#include "m2c_macros.h"

M2C_UNK scrollConsoles_update();
M2C_UNK FrontFntPkt_clear(s32 *);
M2C_UNK tasks_update();
extern s32 *D_0063F92C;

/* Drops the letters of the last frame and updates the consoles and all text tasks, once per frame. */
void TextSystem_beforeFrame(void) {
    scrollConsoles_update();
    FrontFntPkt_clear(D_0063F92C);
    tasks_update();
}
