/* Finds a sprite of a layer that has all flags of the mask, or, with a negative mask, one that lacks some of the flags
   in its complement. The next search goes on behind it. */
#include "sprite_layer.h"

Sprite *func_0051FF88(SpriteLayer *layer, s32 mask)
{
    _Bool match = 1;
    s32 i, index, count;
    Sprite *result;
    if (mask < 0) {
        match = 0;
        mask = ~mask;
    }
    i = 0;
    index = layer->nextSprite;
    count = layer->spriteCount;
    result = 0;
    for (; i < count; i++) {
        Sprite *sprite = &layer->sprites[index];
        if (((sprite->flags & mask) == mask) == match)
            result = sprite;
        index++;
        if (index >= count)
            index = 0;
        if (result) {
            layer->nextSprite = index;
            return result;
        }
    }
    return result;
}
