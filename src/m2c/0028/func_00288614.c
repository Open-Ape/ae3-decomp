/* Frees the place of a texture in a layer. */
#include "sprite_layer.h"

extern SpriteLayer *D_00650BB0[];

void func_00288614(int number, int place)
{
    SpriteLayer *layer = D_00650BB0[number];
    if (layer)
        layer->ids[place] = -1;
}
