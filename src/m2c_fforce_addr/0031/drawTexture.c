/* matching device: -fforce-addr for the stack output arguments */
#include "common.h"

s32 *getTexDb(void);
void TexDb_getSize(s32 *, s32, s32 *, s32 *);
void drawTextureInSize(s32, s32, s32, s32, s32, s32, s32, s32, u8);

/* Draws a texture in its own size as a flat picture, at a place in 1/16 pixels. */
void drawTexture(s32 id, s32 x, s32 y, s32 a, s32 b, s32 c, u8 flags)
{
    s32 width, height;
    s32 *manager = getTexDb();
    TexDb_getSize(manager, id, &width, &height);
    drawTextureInSize(id, x, y, width << 4, height << 4, a, b, c, flags);
}
