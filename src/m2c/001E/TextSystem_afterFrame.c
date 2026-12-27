#include "common.h"
#include "m2c_macros.h"

M2C_UNK FrontFntPkt_afterFrame(s32 *);
M2C_UNK tasks_draw();
void tasks_deleteDead();
extern s32 *D_0063F92C;

/* Draws all text tasks and deletes the finished ones, at the end of each frame that is drawn. */
void TextSystem_afterFrame(void) {
    FrontFntPkt_afterFrame(D_0063F92C);
    tasks_draw();
    tasks_deleteDead();
}
