/*
 * The two buffers of a ClutBlender: how they are made and given back. It belongs into clut_blender.cpp.
 * matching device: -fforce-addr, because retail works the address of a buffer out from its number each time.
 */
#include "game/models/clut_blender.h"

struct TextureManager;

extern "C" {
void *memset(void *, s32, u32);
s32 snprintf(char *, u32, const char *, ...);
void SyncDCache(void *first, void *last);

TextureManager *getTexDb();
s32 TexDb_addWithColors(TextureManager *, const char *name, const char *source, u32 *clut);  /* a texture with a palette of its own */
s32 TexDb_findText(TextureManager *, const char *name);          /* the number of a texture */
void TexDb_removeAt(TextureManager *, s32 texture, u32 *clut);   /* removes a texture */
void ClutBlender_release(ClutBlender *self);
}

ClutBlender::ClutBlender()
{
    current = 0;
    source = -1;
    has256Colors = false;
    ready = false;
    for (s32 i = 0; i < 2; i++) {
        buffers[i].clut = 0;
        buffers[i].texture = -1;
    }
}

void ClutBlender::initialize(const char *source, bool has256Colors)
{
    if (ready)
        return;
    char name[32];
    TextureManager *textures = getTexDb();
    this->source = TexDb_findText(textures, source);
    this->has256Colors = has256Colors;
    s32 count = 256;
    if (!has256Colors)
        count = 16;
    s32 size = count * 8;       /* two buffers with four bytes for each color */
    buffers[0].clut = (u32 *)MemoryManager_allocate(size, "ClutImage", __PRETTY_FUNCTION__);
    buffers[1].clut = buffers[0].clut + count;
    memset(buffers[0].clut, 0, size);
    SyncDCache(buffers[0].clut, (u8 *)buffers[0].clut + size - 1);
    for (s32 i = 0; i < 2; i++) {
        snprintf(name, sizeof(name), "clutblender_%08x", buffers[i].clut);
        buffers[i].texture = TexDb_addWithColors(textures, name, source, buffers[i].clut);
    }
    changed = false;
    ready = true;
}

/* Called by the destructor. */
extern "C" void ClutBlender_release(ClutBlender *self)
{
    if (self->ready) {
        TextureManager *textures = getTexDb();
        for (s32 i = 0; i < 2; i++) {
            if (self->buffers[i].texture >= 0)
                TexDb_removeAt(textures, self->buffers[i].texture, self->buffers[i].clut);
        }
        if (self->buffers[0].clut)
            MemoryManager_free(self->buffers[0].clut);   /* one piece for both */
        self->ready = false;
    }
}
