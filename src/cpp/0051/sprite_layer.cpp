// SpriteLayer::SpriteLayer(int, int, int) (name from the game's own debug text at 0x006EE548): makes a layer with room
// for a number of textures and of sprites. The game has one copy of the constructor, the one for a complete object.
#include "sprite_layer.h"

extern "C" {
extern const char D_006EE548[]; /* "SpriteLayer::SpriteLayer(int, int, int)" */
extern const char D_006EE570[]; /* "SpriteLayer" */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_00288828(Sprite *);      /* sets a sprite to its defaults */
void func_00520E5C(SpriteLayer *); /* sets up the list of the sprites that are shown */
}

SpriteLayer::SpriteLayer(int layer, int textures, int sprites)
{
    if (layer == 0)
        list = 0;
    else if (layer == 0x21)
        list = 0x22;
    else
        list = layer + 1;

    ids = 0;
    sizes = 0;
    count = textures;
    if (textures > 0) {
        ids = new s32[textures];
        sizes = new TextureSize[textures];
        for (s32 i = 0; i < count; i++)
            ids[i] = -1;
    }

    nextSprite = 0;
    this->sprites = 0;
    spriteCount = sprites;
    if (sprites > 0) {
        this->sprites = (Sprite *)func_0036EDAC(sprites * sizeof(Sprite), D_006EE570, D_006EE548);
        for (s32 i = 0; i < spriteCount; i++) {
            func_00288828(&this->sprites[i]);
            this->sprites[i].link.layer = layer;
        }
    }
    func_00520E5C(this);
}
