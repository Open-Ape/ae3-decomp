#include "common.h"
#include "screen_layout.h"

struct Vec4;

struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Layout inferred from the image setup, position and color stores. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0x44 - 0x18];
    f32 ox, oy, rx, ry, rz;
    f32 pivotX, pivotY;
    u16 width, height;
    f32 u0, v0, u1, v1;
    u32 colors[4];
    u8 layer, mode;

    void tint(u32 c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

extern "C" {
Sprite *spriteLayers_newSprite(s32);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setPriority(Sprite *, s32, u8);
s32 spriteLayers_addTexture(s32, const char *);
s32 spriteLayers_findTexture(s32, const char *);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);

extern s32 D_00631A70;
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
f32 TextLabel_setOpacity(void *, f32);
Vec4 TextLabel_getLastLetterBox(void *);
}

/* Inferred from the opacity ramp and horizontal scroll. */
struct Overlay {
    u8 pad[0x20];
    f32 x, pad24, y, pad2C;
    f32 amount, step;
    u8 active, visible;
};

/* Moves the running text line in every picture 3 points to the left, starts it again at the right edge, and draws the
 * dark bar behind it. */
extern "C" void ButtonHelp_updateText(Overlay *self)
{
    /* matching device: separate decay stores preserve the two ramp paths. */
    if (self->active) {
        if ((s32)(self->amount * 100.0f) == 100)
            self->amount = 1.0f;
        else if (self->amount > 1.0f)
            self->amount -= self->step;
        else if (self->amount < 1.0f)
            self->amount += self->step;
        self->step *= 0.86f;
    } else {
        if ((s32)(self->amount * 100.0f) == 0)
            self->amount = 0.0f;
        else if (self->amount > 0.0f)
            self->amount -= self->step;
        else if (self->amount < 0.0f)
            self->amount += self->step;
        self->step *= 0.86f;
    }

    f32 zero = 0.0f;
    if (self->amount >= zero) {
        f32 one = 1.0f;
        spriteLayers_addTexture(3, ".draw");
        s32 tex = spriteLayers_findTexture(3, ".draw");
        Sprite *s = spriteLayers_newSprite(3);
        Sprite_setTexture(s, tex, -1, -1);
        Sprite_setPriority(s, 0, 1);
        s->mode = 6;
        s->layer = 0;
        s->ox = 0.5f;
        s->oy = 0.5f;
        s->pivotX = 0.5f;
        s->pivotY = 0.5f;
        s->tint(0x60000000);
        Sprite_setRect(s, zero, zero, one, self->amount * 0.125f);
        s->u0 = zero;
        s->v0 = zero;
        s->u1 = one;
        s->v1 = one;
        s->flags |= 2;
    }

    if ((u8)SHandle_isAlive(D_00631A70)) {
        if (self->visible)
            TextLabel_setOpacity(SHandle_h2p(D_00631A70), 1.0f);
        else
            TextLabel_setOpacity(SHandle_h2p(D_00631A70), zero);
        self->x -= 3.0f;
        PLACE_LABEL(SHandle_h2p(D_00631A70), m2c_ee_vec4_bits(self->x, self->y, 1.0f, 1.0f));
        if (TextLabel_getLastLetterBox(SHandle_h2p(D_00631A70))[0] <= -10.0f)
            self->x = 512.0f;
    }
}
