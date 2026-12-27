/*
 * ClutAnimation: colors of a texture that change without end. The header says how it is used.
 */
#include "game/enemies/clut_animation.h"

/* All textures of the game. */
struct TextureTable;

/* Two shares, one for the color of each side, repeated for all pairs of numbers. */
union BlendShares {
    s16 half[8];
    s32 word[4];
    s128 all;
};

union ChannelMask {
    s64 pair[2];
    s128 all;
};

extern "C" {
extern f32 game_pictureTime;                  /* seconds since the last frame */
extern const s64 D_006CF0F8;            /* 0x00FF00FF00FF00FF: every second byte */

s32 AnimOptions_parse(const char *text, ClutOptions *options); /* reads the options from their text */

TextureTable *getTexDb();
s32 TexDb_find(TextureTable *self, const char *name);        /* the number of a texture */
const void *TexDb_getColors(TextureTable *self, s32 texture);     /* its colors */
void TexDb_removeAt(TextureTable *self, s32 texture, u32 *clut); /* deletes such a texture */

void MemoryManager_free(void *memory);
void SyncDCache(void *first, void *last);
/* out = a * first share + b * second share, for all bytes of a row of colors. Both shares together are 256. */
void packedPixels_blend(void *out, const void *a, const void *b, s32 bytes, s128 shares, s128 mask);

/* The letter, or 0 for ':', which ends a label. */
s8 clutAnimation_labelLetter(s8 letter)
{
    return ((letter ^ ':') == 0) ? 0 : letter;
}

/* Whether two labels are the same. A label ends with ':' or with the text. */
s32 clutAnimation_isSameLabel(const char *a, const char *b)
{
    s32 letter;

    while (clutAnimation_labelLetter(*a) != 0) {
        letter = clutAnimation_labelLetter(*a);
        a++;
        if (letter != clutAnimation_labelLetter(*b++))
            return 0;
    }
    letter = clutAnimation_labelLetter(*a);
    letter ^= clutAnimation_labelLetter(*b);
    return letter == 0;
}

/* The clip that follows a clip with these options: the one with the label of a jump, the beginning of the loop, or the next one in
 * the list. A jump that finds no label ends at the border of the loop. looped: whether it went back to the beginning of a loop. */
const ClutClip *clutAnimation_getNextClip(const ClutClip *clip, const ClutOptions *options, bool *looped)
{
    if (options->flags & ClutOptions::JUMP_BACK) {
        const ClutClip *next = clip;
        ClutOptions found = *options;
        while (!clutAnimation_isSameLabel(options->jumpLabel, next->options) && !(found.flags & ClutOptions::BEGIN)) {
            next--;
            AnimOptions_parse(next->options, &found);
        }
        *looped = false;
        return next;
    }
    if (options->flags & ClutOptions::JUMP_FORWARD) {
        const ClutClip *next = clip;
        ClutOptions found = *options;
        while (!clutAnimation_isSameLabel(options->jumpLabel, next->options) && !(found.flags & ClutOptions::END)) {
            next++;
            AnimOptions_parse(next->options, &found);
        }
        *looped = false;
        return next;
    }
    if (options->flags & ClutOptions::END) {
        const ClutClip *next = clip;
        ClutOptions found = *options;
        while (!(found.flags & ClutOptions::BEGIN)) {
            next--;
            AnimOptions_parse(next->options, &found);
        }
        *looped = true;
        return next;
    }
    *looped = false;
    return clip + 1;
}
}

/* matching device: the slots as seen from a field 0x20 bytes in front of them, from which the game counts their places. */
struct SlotsBehind {
    u8 before[0x20];
    ClutSlot slots[2];
};

static inline SlotsBehind *slotsOf(ClutAnimation *self)
{
    return (SlotsBehind *)&self->options.endSignal;
}

ClutAnimation::ClutAnimation() : clip(0), current(0), source(-1), full(false), ready(false)
{
    /* matching device: loops with goto here and in the next two functions, so that the index stays a number; and its registers. */
    register s32 i asm("t4") = 0;
next:
    register s32 none asm("t7") = -1;
    register u8 *place asm("t5") = (u8 *)this;
    place += i * sizeof(ClutSlot);
    asm("" : "+r"(none));
    i++;
    ClutSlot *slot = &((ClutAnimation *)place)->slots[0];
    slot->texture = none;
    slot->clut = 0;
    if (i < 2)
        goto next;
}

/* Deletes the two textures and their colors. */
ClutAnimation::~ClutAnimation() throw()
{
    TextureTable *textures = getTexDb();
    s32 i = 0;
next:
    ClutSlot *slot = &slots[i];
    i++;
    if (slot->texture >= 0)
        TexDb_removeAt(textures, slot->texture, slot->clut);
    if (i < 2)
        goto next;
    if (slots[0].clut)
        MemoryManager_free(slots[0].clut);
}

/* ClutAnimation::initialize stands here in the original: clut_animation/initialize.cpp. */

extern "C" {
void ClutAnimation_setClip(ClutAnimation *self, const ClutClip *clip)
{
    self->clip = clip;
    AnimOptions_parse(clip->options, &self->options);
    self->timeLeft = self->options.time;
    TextureTable *textures = getTexDb();
    self->from = TexDb_getColors(textures, TexDb_find(textures, clip[0].texture));
    self->to = TexDb_getColors(textures, TexDb_find(textures, clip[1].texture));
}

void ClutAnimation_update(ClutAnimation *self)
{
    if (!self->clip)
        return;
    ChannelMask mask;
    mask.pair[0] = mask.pair[1] = D_006CF0F8;
    self->current ^= 1;
    s32 count = 256;
    if (!self->full)
        count = 16;
    s32 size = count * 4;
    s32 fromShare;                      /* 256 = all */
    if (self->manual)
        fromShare = (s32)((1.0f - self->share) * 256.0f);
    else
        fromShare = (s32)(self->timeLeft * 256.0f / self->options.time);
    BlendShares shares;
    shares.half[0] = fromShare;
    shares.half[1] = 256 - fromShare;
    shares.word[1] = shares.word[2] = shares.word[3] = shares.word[0];
    SlotsBehind *behind = slotsOf(self);
    packedPixels_blend(behind->slots[self->current].clut, self->from, self->to, size, shares.all, mask.all);
    u8 *colors = (u8 *)behind->slots[self->current].clut;
    SyncDCache(colors, colors + size - 1);
    if (!self->manual) {
        self->timeLeft -= game_pictureTime;
        if (self->timeLeft < 0.0f) {
            bool looped;
            ClutAnimation_setClip(self, clutAnimation_getNextClip(self->clip, &self->options, &looped));
        }
    }
}
}
