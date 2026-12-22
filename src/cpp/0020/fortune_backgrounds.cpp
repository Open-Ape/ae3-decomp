// Background steps of the fortune telling screens: load the texture group and place the full-screen sprites.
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
extern s32 D_00649DC4;
s32 func_0025B1E0(Step *);
void func_0025B284(Step *, s32);
void func_00288498(s32, s32, s32);
void func_00288530(s32);
s32 func_002885D8(s32, const char *);
s32 func_00288684(s32, const char *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
}

struct Result {
    u8 pad[0x1574];
    Sprite *background;
};

struct Birthday {
    u8 pad[0x8C0];
    Sprite *background;
};

static inline void fit(Sprite *sprite)
{
    sprite->flags &= ~2;
    sprite->sy = sprite->sy * D_00649DC4 * 0.002232142724f;
    sprite->otherY = sprite->otherY * D_00649DC4 * 0.002232142724f;
}

extern "C" void func_002027A4(Result *self, Step *step)
{
    s32 texture;
    Sprite *sprite;
    s32 state = func_0025B1E0(step);
    if (state < 0)
        return;
    if (state < 2) {
        func_00288530(0x21);
        func_00288498(0x21, 0x10, 0x20);
        texture = func_002885D8(0x21, "back1");
        self->background = func_002886C0(0x21);
        self->background->y = self->background->x = 0.0f;
        func_00288AB0(self->background, texture, -1, -1);
        fit(self->background);
        func_00288BD4(self->background, 0, 1);
        if (func_0025B1E0(step) == 1) {
            func_002885D8(0x21, "base");
            sprite = func_002886C0(0x21);
            sprite->cx = 0.341796875f;
            sprite->cy = 0.5178570747f;
            texture = func_00288684(0x21, "base");
            func_00288AB0(sprite, texture, -1, -1);
            fit(sprite);
            func_00288BD4(sprite, 0, 1);
        }
        func_0025B284(step, 2);
    }
}

extern "C" void func_001F6A58(Birthday *self, Step *step)
{
    s32 texture;
    Sprite *sprite;
    s32 state = func_0025B1E0(step);
    if (state < 0)
        return;
    if (state < 3) {
        func_00288530(0x21);
        func_00288498(0x21, 0x10, 0x20);
        func_002885D8(0x21, "back1");
        self->background = func_002886C0(0x21);
        self->background->y = self->background->x = 0.0f;
        texture = func_00288684(0x21, "back1");
        func_00288AB0(self->background, texture, -1, -1);
        fit(self->background);
        func_00288BD4(self->background, 0, 1);
        if (func_0025B1E0(step) == 1) {
            func_002885D8(0x21, "base");
            sprite = func_002886C0(0x21);
            sprite->cx = 0.640625f;
            sprite->cy = 0.4642856717f;
            texture = func_00288684(0x21, "base");
            func_00288AB0(sprite, texture, -1, -1);
            fit(sprite);
            func_00288BD4(sprite, 0, 1);
        }
        if (func_0025B1E0(step) == 2) {
            func_002885D8(0x21, "base");
            sprite = func_002886C0(0x21);
            sprite->cx = 0.341796875f;
            sprite->cy = 0.5178570747f;
            texture = func_00288684(0x21, "base");
            func_00288AB0(sprite, texture, -1, -1);
            fit(sprite);
            func_00288BD4(sprite, 0, 1);
        }
        func_0025B284(step, 3);
    }
}
