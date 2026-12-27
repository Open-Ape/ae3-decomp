#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 u;
    f32 v;
    f32 x;
    f32 y;
    u8 pad18[0xC];
    f32 sx;
    u8 pad28[4];
    f32 sy;
} Sprite;

typedef struct {
    u8 pad0[0x85C];
    Sprite *sprite;
} Obj;

extern s32 pictureHeight;
extern char D_006DDA68[];
extern char D_006DDA70[];
s32 Task_getStep(void *);
void Task_setStep(void *, s32);
void spriteLayers_delete(s32);
void spriteLayers_create(s32, s32, s32);
s32 spriteLayers_addTexture(s32, char *);
Sprite *spriteLayers_newSprite(s32);
s32 spriteLayers_findTexture(s32, char *);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setPriority(Sprite *, s32, s32);

/* Builds the background pictures of the title menu, with the base plate at the place for the menu or for the
 * explanation. */
void FortuneTitle_runBackGround(Obj *self, void *arg1)
{
    s32 st = Task_getStep(arg1);
    f32 k;
    Sprite *s;
    Sprite *b;
    s32 lt;

    if (st < 0)
        return;
    lt = st < 2;
    if (lt == 0)
        return;
    k = 0.002232142724f;
    spriteLayers_delete(0x21);
    spriteLayers_create(0x21, 2, 2);
    spriteLayers_addTexture(0x21, D_006DDA68);
    s = spriteLayers_newSprite(0x21);
    {
        f32 zero = 0;
        self->sprite = s;
        s->u = zero;
        s->v = zero;
    }
    Sprite_setTexture(self->sprite, spriteLayers_findTexture(0x21, D_006DDA68), -1, -1);
    {
        Sprite *t = self->sprite;
        t->flags &= ~2;
#ifndef VERSION_SCPS_15096
        t->sx = t->sx * (f32)pictureHeight * k;
        t->sy = t->sy * (f32)pictureHeight * k;
#endif
        Sprite_setPriority(t, 0, 1);
    }
    spriteLayers_addTexture(0x21, D_006DDA70);
    b = spriteLayers_newSprite(0x21);
    Sprite_setTexture(b, spriteLayers_addTexture(0x21, D_006DDA70), -1, -1);
#ifndef VERSION_SCPS_15096
    b->sx = b->sx * (f32)pictureHeight * k;
    b->sy = b->sy * (f32)pictureHeight * k;
#endif
    if (Task_getStep(arg1) == 0) {
#ifdef VERSION_SCPS_15096
        b->u = 28.0f;
        b->v = 208.0f;
    } else {
        b->u = 175.0f;
        b->v = 232.0f;
#else
        b->x = 0.0546875f;
        b->y = 0.4642856717f;
    } else {
        b->x = 0.341796875f;
        b->y = 0.5178570747f;
#endif
    }
    b->flags &= ~2;
    Sprite_setPriority(b, 0, 1);
    Task_setStep(arg1, 2);
}
