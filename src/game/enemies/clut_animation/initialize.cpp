/*
 * ClutAnimation::initialize, apart from clut_animation.cpp because it matches only with -fforce-addr.
 */
#include "game/enemies/clut_animation.h"

struct TextureTable;                    /* all textures of the game */

extern "C" {
TextureTable *getTexDb();
s32 TexDb_findText(TextureTable *self, const char *name);        /* the number of a texture */
/* Makes a texture with the picture of another one and colors of its own. */
s32 TexDb_addWithColors(TextureTable *self, const char *name, const char *like, u32 *clut);
void *MemoryManager_allocate(s32 size, const char *what, const char *function); /* takes memory */
void SyncDCache(void *first, void *last);
void *memset(void *memory, s32 value, u32 size);
s32 snprintf(char *out, u32 size, const char *format, ...);
}

void ClutAnimation::initialize(const char *name, bool full, bool manual)
{
    char label[32];
    TextureTable *textures = getTexDb();
    source = TexDb_findText(textures, name);
    this->full = full;
    s32 count = 256;
    if (!full)
        count = 16;
    this->manual = manual;
    share = 0.0f;
    s32 size = count * 8;               /* two tables, four bytes for each color */
    slots[0].clut = (u32 *)MemoryManager_allocate(size, "ClutImage", __PRETTY_FUNCTION__);
    slots[1].clut = slots[0].clut + count;
    memset(slots[0].clut, 0, size);
    SyncDCache(slots[0].clut, (u8 *)slots[0].clut + size - 1);
    for (s32 i = 0; i < 2; i++) {
        snprintf(label, sizeof(label), "clutanim_%08x", slots[i].clut);
        slots[i].texture = TexDb_addWithColors(textures, label, name, slots[i].clut);
    }
    ready = true;
}
