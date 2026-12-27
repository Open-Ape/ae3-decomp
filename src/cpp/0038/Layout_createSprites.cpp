#include "common.h"

/* Layout inferred from the image setup, position and color stores. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0x30 - 0x18];
    f32 sx, sy, scaleX, scaleY, scaleZ;
    f32 ox, oy, rx, ry, rz;
    f32 pivotX, pivotY;
    u16 width, height;
    f32 u0, v0, u1, v1;
    u32 colors[4];
    u8 layer, mode;
    u8 gap86[0x94 - 0x86];
    s32 group;
    u8 gap98[0xA4 - 0x98];

    void tint(u32 c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

extern "C" {
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setPriority(Sprite *, s32, u8);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);
void Sprite_construct(Sprite *);
s32 spriteLayers_addTexture(s32, const char *);
s32 spriteLayers_findTexture(s32, const char *);
}

/* Inferred from the 0x18 slot stride and the image and layout accesses. */
struct Image {
    u8 pad[0x20];
    char name[0x20];
    u8 gap[0x20];
    f32 x, y, w, h;
    u8 gap70[8];
    f32 scaleX, scaleY, rotation, opacity;
    u8 gap88[0xAD - 0x88];
    u8 layer;
    u8 gapAE[2];
    s16 pivotX, pivotY, offsetX, offsetY;
};

struct Slot {
    Sprite *sprite;
    u8 gap[0x10];
    bool active;
};

struct Group {
    struct Layout {
        u8 pad[3];
        u8 version, count;
    } *layout;
    u32 unk;
    Slot *slots;
};

extern "C" Image *Layout_getPicture(Group *, s32);
extern "C" void Layout_insetPictureTexture(Group *, s32, f32, f32, f32, f32);

static inline Sprite *createSprite(s32 group)
{
    Sprite *s = new Sprite;
    Sprite_construct(s);
    if (!s)
        return NULL;
    s->group = group;
    return s;
}

extern "C" void Layout_createSprites(Group *g, s32 group)
{
    for (s32 i = 0; i < g->layout->count; ++i) {
        Image *image = Layout_getPicture(g, i);
        spriteLayers_addTexture(group, image->name);
        s32 tex = spriteLayers_findTexture(group, image->name);
        g->slots[i].sprite = createSprite(group);
        Sprite_setTexture(g->slots[i].sprite, tex, -1, -1);
        {
            Sprite *s = g->slots[i].sprite;
            s->flags &= ~2;
            Sprite_setPriority(s, 3, 1);
        }
        g->slots[i].sprite->mode = 4;
        /* matching device: carry the RGB base in t5 across activation. */
        register u32 rgb asm("t5") = 0x808080;
        asm("" : "+r"(rgb));
        {
            g->slots[i].active = true;
            Sprite *s = g->slots[i].sprite;
            u32 alpha = (u32)(s32)(image->opacity * 128.0f) << 24;
            /* matching device: add alpha first and retain the result in the RGB register. */
            asm("addu %0,%1,%0" : "+r"(rgb) : "r"(alpha));
            s->tint(rgb);
            s->layer = image->layer;
        }
        if (g->layout->version >= 2) {
            Sprite *s = g->slots[i].sprite;
            s->pivotX = image->pivotX * 0.01f;
            s->pivotY = image->pivotY * 0.01f;
            s->ox = image->offsetX * 0.01f;
            s->oy = image->offsetY * 0.01f;
        } else {
            Sprite *s = g->slots[i].sprite;
            s->pivotX = 0.5f;
            s->pivotY = 0.5f;
            s->ox = 0.5f;
            s->oy = 0.5f;
        }

        f32 y = image->y;
        f32 zero = 0.0f;
        if ((y >= zero) & (y <= 0.000668f))
            image->y = zero;
        if ((image->h >= 0.999332f) & (image->h <= 1.0f))
            image->h = 1.0f;

        Sprite *s = g->slots[i].sprite;
        f32 angle = image->rotation;
        s->rx = zero;
        s->ry = zero;
        s->rz = angle;
        f32 sx = image->scaleX, sy = image->scaleY;
        s->scaleX = sx;
        s->scaleY = sy;
        s->scaleZ = 1.0f;
        Sprite_setRect(s, image->x, image->y, image->w, image->h);
        Layout_insetPictureTexture(g, i, 0.5f, 0.5f, 0.5f, 0.5f);
    }
}
