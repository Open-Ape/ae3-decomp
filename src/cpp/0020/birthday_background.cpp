// Background step of the birthday entry of the fortune telling: loads the texture group and places the full-screen sprites.
#include "common.h"

/* Field names are inferred from their uses. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0xC];
    f32 sy;
    f32 otherX, otherY;
};
struct Step;

extern "C" {
extern s32 pictureHeight;
s32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
s32 spriteLayers_addTexture(s32, const char *);
s32 spriteLayers_findTexture(s32, const char *);
Sprite *spriteLayers_newSprite(s32);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setPriority(Sprite *, s32, u8);
}

struct Birthday {
    u8 pad[0x8C0];
    Sprite *background;
};

static inline void fit(Sprite *sprite)
{
    sprite->flags &= ~2;
#ifndef VERSION_SCPS_15096
    sprite->sy = sprite->sy * pictureHeight * 0.002232142724f;
    sprite->otherY = sprite->otherY * pictureHeight * 0.002232142724f;
#endif
}

extern "C" void Fortune12Signs_runBackGround(Birthday *self, Step *step)
{
    s32 texture;
    Sprite *sprite;
    s32 state = Task_getStep(step);
    if (state < 0)
        return;
    if (state < 3) {
        spriteLayers_delete(0x21);
        spriteLayers_create(0x21, 0x10, 0x20);
        spriteLayers_addTexture(0x21, "back1");
        self->background = spriteLayers_newSprite(0x21);
        self->background->y = self->background->x = 0.0f;
        texture = spriteLayers_findTexture(0x21, "back1");
        Sprite_setTexture(self->background, texture, -1, -1);
        fit(self->background);
        Sprite_setPriority(self->background, 0, 1);
        if (Task_getStep(step) == 1) {
            spriteLayers_addTexture(0x21, "base");
            sprite = spriteLayers_newSprite(0x21);
#ifdef VERSION_SCPS_15096
            sprite->x = 328.0f;
            sprite->y = 208.0f;
#else
            sprite->cx = 0.640625f;
            sprite->cy = 0.4642856717f;
#endif
            texture = spriteLayers_findTexture(0x21, "base");
            Sprite_setTexture(sprite, texture, -1, -1);
            fit(sprite);
            Sprite_setPriority(sprite, 0, 1);
        }
        if (Task_getStep(step) == 2) {
            spriteLayers_addTexture(0x21, "base");
            sprite = spriteLayers_newSprite(0x21);
#ifdef VERSION_SCPS_15096
            sprite->x = 175.0f;
            sprite->y = 232.0f;
#else
            sprite->cx = 0.341796875f;
            sprite->cy = 0.5178570747f;
#endif
            texture = spriteLayers_findTexture(0x21, "base");
            Sprite_setTexture(sprite, texture, -1, -1);
            fit(sprite);
            Sprite_setPriority(sprite, 0, 1);
        }
        Task_setStep(step, 3);
    }
}
