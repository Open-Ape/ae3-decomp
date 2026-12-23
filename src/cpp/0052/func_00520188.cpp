// Finds the place of a texture in a layer. Returns -1 if the layer does not have it.
#include "sprite_layer.h"

extern "C" s32 *func_0028A31C();
extern "C" s32 func_0028A508(s32 *, const char *);

extern "C" s32 func_00520188(SpriteLayer *layer, const char *name)
{
    s32 place = -1;
    s32 id = func_0028A508(func_0028A31C(), name);
    s32 i;
    if (id >= 0) {
        for (i = 0; i < layer->count; i++) {
            if (layer->ids[i] == id) {
                place = i;
                break;
            }
        }
    }
    return place;
}
