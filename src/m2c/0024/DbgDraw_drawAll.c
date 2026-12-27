#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_drawAll(s32, void *);

/* Draws all queued debug shapes into a layer of the picture; called once per picture. */
void DbgDraw_drawAll(s32 *arg0, void *arg1) {
    DbgDrawState_drawAll(*arg0, arg1);
}
