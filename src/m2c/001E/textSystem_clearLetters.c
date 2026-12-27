#include "common.h"
#include "m2c_macros.h"

M2C_UNK FrontFntPkt_clear(s32 *);
extern s32 *D_0063F92C;

/* Drops the letters collected for the present frame; nothing calls it. */
void textSystem_clearLetters(void) {
    FrontFntPkt_clear(D_0063F92C);
}
