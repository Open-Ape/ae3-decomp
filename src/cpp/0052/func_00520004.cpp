// Finds the place of a texture in a layer, or gives it a free one. Returns -1 if there is no such texture or no place.
#include "sprite_layer.h"

extern "C" s32 *func_0028A31C();
extern "C" s32 func_0028A508(s32 *, const char *);
extern "C" void func_0028A554(s32 *, s32, s32 *, s32 *);

extern "C" s32 func_00520004(SpriteLayer *layer, const char *name)
{
    s32 id = func_0028A508(func_0028A31C(), name);
    if (id >= 0) {
        for (s32 i = 0; i < layer->count; ++i) {
            if (layer->ids[i] == id)
                return i;
        }
        for (s32 i = 0; i < layer->count; ++i) {
            if (layer->ids[i] == -1) {
                s32 width, height;
                layer->ids[i] = id;
                func_0028A554(func_0028A31C(), id, &width, &height);
                layer->sizes[i].width = width;
                layer->sizes[i].height = height;
                return i;
            }
        }
        id = -1;
    }
    return id;
}
