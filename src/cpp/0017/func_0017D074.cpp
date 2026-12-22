#include "common.h"

/* Inferred from the texture name parser, func_0023DEC0. */
struct TextureTag {
    s32 flags;
    const char *first;
    const char *last;
    const char *label;
    s32 count;
    f32 duration;
    f32 values[3];
};

struct TextureEntry {
    s32 model;
    const char *name;
};

struct Palette {
    u8 *colors;
    s32 handle;
};

/* Fades between the palettes of two texture entries. */
struct PaletteFade {
    void *vt;
    TextureTag tag;
    TextureEntry *entry;
    Palette palettes[2];
    s32 current;
    s32 state;
    void *from;
    void *to;
    f32 remaining;
    f32 weight;
    bool wide;
    bool manual;
};

/* The palette lookups count from the last-name field of the tag. */
struct PaletteBlock {
    u8 pad[0x20];
    Palette palettes[2];
};

/* Two weights for each pair of 16-bit channels. */
union BlendWeights {
    s16 half[8];
    s32 word[4];
    s128 all;
};

union ChannelMask {
    s64 pair[2];
    s128 all;
};

extern "C" {
void func_00100400(void *, const void *, const void *, s32, s128, s128);
void func_004363D8(void *, void *);
TextureEntry *func_0017CA8C(TextureEntry *, const TextureTag *, bool *);
void func_0017CFE8(PaletteFade *, TextureEntry *);
extern const s64 D_006CF0F8;
extern f32 D_00635488;
}

extern "C" void func_0017D074(PaletteFade *self)
{
    if (!self->entry)
        return;
    ChannelMask mask;
    mask.pair[0] = mask.pair[1] = D_006CF0F8;
    self->current ^= 1;
    s32 count = 256;
    if (!self->wide)
        count = 16;
    s32 size = count * 4;
    s32 weight;
    if (self->manual)
        weight = (s32)((1.0f - self->weight) * 256.0f);
    else
        weight = (s32)(self->remaining * 256.0f / self->tag.duration);
    BlendWeights blend;
    blend.half[0] = weight;
    blend.half[1] = 256 - weight;
    blend.word[1] = blend.word[2] = blend.word[3] = blend.word[0];
    PaletteBlock *block = (PaletteBlock *)&self->tag.last;
    func_00100400(block->palettes[self->current].colors, self->from, self->to, size, blend.all, mask.all);
    u8 *colors = block->palettes[self->current].colors;
    func_004363D8(colors, colors + size - 1);
    if (!self->manual) {
        self->remaining -= D_00635488;
        if (self->remaining < 0.0f) {
            bool looped;
            func_0017CFE8(self, func_0017CA8C(self->entry, &self->tag, &looped));
        }
    }
}
