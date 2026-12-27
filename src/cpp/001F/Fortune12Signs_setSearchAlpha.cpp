// Fortune12Signs_setSearchAlpha: sets the opacity of a widget's frame (at 70 %), its four side panels and its 2x4 grid of cells.
#include "common.h"

/* Four corner colours, each 0xAABBGGRR. */
struct Sprite {
    u8 unk0[0x70];
    u32 color[4];

    u32 getColor(s32 i) const { return color[i]; }
    void setColor(s32 i, u32 value) { color[i] = value; }
    void setAlpha(s32 i, f32 alpha) { setColor(i, (getColor(i) & 0xFFFFFF) | ((u32)alpha << 24)); }
};

struct Node {
    s32 unk0;
    Sprite sprite;

    void setAlpha(s32 i, f32 alpha) { sprite.setAlpha(i, alpha); }
    void setCornerAlpha(s32 i, f32 alpha)
    {
        sprite.color[i] = (sprite.color[i] & 0xFFFFFF) | ((u32)alpha << 24);
    }
};

struct Widget {
    u8 unk0[0x848];
    Node *frame;      /* 0x848 */
    Node *side[4];    /* 0x84C */
    Node *cell[2][4]; /* 0x85C */
};

extern "C" void Fortune12Signs_setSearchAlpha(Widget *self, f32 alpha)
{
    for (s32 i = 0; i < 4; i++) {
        self->frame->setAlpha(i, alpha * 0.7f);
    }

    for (s32 j = 0; j < 4; j++) {
        for (s32 i = 0; i < 4; i++) {
            self->side[j]->setAlpha(i, alpha);
        }
    }

    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 4; column++) {
            for (s32 i = 0; i < 4; i++) {
                self->cell[row][column]->setCornerAlpha(i, alpha);
            }
        }
    }
}
