// Takes a texture out of a layer.
#include "sprite_layer.h"

extern "C" s32 *func_0028A31C();
extern "C" s32 func_0028A508(s32 *, const char *);

extern "C" void func_00520104(SpriteLayer *layer, const char *name)
{
    s32 id = func_0028A508(func_0028A31C(), name);
    s32 i;
    if (id < 0) {
        return;
    }
    for (i = 0; i < layer->count; i++) {
        if (layer->ids[i] == id) {
            layer->ids[i] = -1;
            return;
        }
    }
}
