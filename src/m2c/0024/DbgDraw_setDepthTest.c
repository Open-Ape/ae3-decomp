#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_setDepthTest(s32, s32);

/* Sets whether the debug shapes queued from now on are hidden by things in front of them. */
void DbgDraw_setDepthTest(s32 *arg0, s32 arg1) {
    DbgDrawState_setDepthTest(*arg0, arg1 & 0xFF);
}
