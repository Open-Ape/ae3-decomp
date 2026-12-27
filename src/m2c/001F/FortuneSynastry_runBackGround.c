#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 u;
    f32 v;
    u8 pad10[0x14];
    f32 sx;
    u8 pad28[4];
    f32 sy;
} Sprite;

typedef struct {
    u8 pad0[0xA54];
    Sprite *sprite;
} Obj;

extern s32 pictureHeight;
extern char D_006DD608[];
extern char D_006DD610[];
s32 Task_getStep(void *);
void Task_setStep(void *, s32);
void spriteLayers_delete(s32);
_Bool spriteLayers_create(s32, s32, s32);
s32 spriteLayers_addTexture(s32, char *);
Sprite *spriteLayers_newSprite(s32);
s32 spriteLayers_findTexture(s32, char *);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setPriority(Sprite *, s32, s32);

/* Builds the background pictures of the comparison again whenever a page sets its step: without or with the base plate. */
void FortuneSynastry_runBackGround(Obj *self_, void *arg1)
{
    register Obj *self asm("s0") = self_; /* matching device: register pin */
    s32 st = Task_getStep(arg1);
    f32 k;
    s32 tex;
    Sprite *s;

    s32 lt;

    if (st < 0)
        return;
    lt = st < 2;
    if (lt == 0)
        return;
    k = 0.002232142724f;
    spriteLayers_delete(0x21);
    spriteLayers_create(0x21, 0x10, 0x20);
    tex = spriteLayers_addTexture(0x21, D_006DD608);
    s = spriteLayers_newSprite(0x21);
    {
        f32 zero = 0;
        self->sprite = s;
        s->u = zero;
        s->v = zero;
    }
    Sprite_setTexture(s, tex, -1, -1);
    {
        Sprite *t = self->sprite;
        t->flags &= ~2;
#ifndef VERSION_SCPS_15096
        t->sx = t->sx * (f32)pictureHeight * k;
        t->sy = t->sy * (f32)pictureHeight * k;
#endif
        Sprite_setPriority(t, 0, 1);
    }
    if (Task_getStep(arg1) == 1) {
        spriteLayers_addTexture(0x21, D_006DD610);
        Sprite *spr = spriteLayers_newSprite(0x21);
        spr->u = 175.0f;
        spr->v = 232.0f;
        s32 texture = spriteLayers_findTexture(0x21, D_006DD610);
        /* matching device: preserve argument preparation order. */
        register Sprite * a asm("a0") = spr;
        register s32 b asm("a1") = texture;
        __asm__("" : "+r"(b) : "r"(a));
        Sprite_setTexture(a, b, -1, -1);
        spr->flags &= ~2;
#ifndef VERSION_SCPS_15096
        spr->sx = spr->sx * (f32)pictureHeight * k;
        spr->sy = spr->sy * (f32)pictureHeight * k;
#endif
        Sprite_setPriority(spr, 0, 1);
    }
    Task_setStep(arg1, 2);
}
