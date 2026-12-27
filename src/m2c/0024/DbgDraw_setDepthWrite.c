#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_setDepthWrite(s32, s32);

/* Sets whether the debug shapes queued from now on also write their depth, so that they hide what is drawn behind them
 * later. */
void DbgDraw_setDepthWrite(s32 *arg0, s32 arg1) {
    DbgDrawState_setDepthWrite(*arg0, arg1 & 0xFF);
}
