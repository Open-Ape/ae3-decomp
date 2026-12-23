// Makes a layer for sprites unless there is one of that number. Returns whether it was made.
/* matching device: the constructor cannot throw, so that the compiler adds no code that frees the memory again. */
#define SPRITE_LAYER_THROWS throw()
#include "sprite_layer.h"

extern "C" {
bool func_0028843C(s32 layer) throw(); /* is there a layer of that number? */
extern SpriteLayer *D_00650BB0[]; /* 34 layers */

bool func_00288498(s32 layer, s32 textures, s32 sprites)
{
    if (func_0028843C(layer))
        return false;
    SpriteLayer *made = new SpriteLayer(layer, textures, sprites);
    if (made != 0) {
        D_00650BB0[layer] = made;
        return true;
    }
    return false;
}
}
