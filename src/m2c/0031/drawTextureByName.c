#include "common.h"

s32 *getTexDb(void);
s32 TexDb_find(s32 *, const void *);
void drawTexture(s32, s32, s32, s32, s32, s32, u8);

/* Draws a texture from the database, found by name, as a flat picture; nothing happens if there is none of this name. */
void drawTextureByName(const void *key, s32 x, s32 y, s32 a, s32 b, s32 c, u8 flags)
{
    s32 id = TexDb_find(getTexDb(), key);
    if (id >= 0)
        drawTexture(id, x, y, a, b, c, flags);
}
