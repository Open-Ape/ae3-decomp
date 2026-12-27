#include "common.h"
#include "m2c_macros.h"

M2C_UNK FrontFntPkt_afterFrame(s32 *);
extern s32 *D_0063F92C;

/* Tells the collection of letters that the frame is over, which has no effect; nothing calls it. */
void textSystem_endLetters(void) {
    FrontFntPkt_afterFrame(D_0063F92C);
}
