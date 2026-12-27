#include "common.h"

/* Sets the opacity of one slot and passes the resulting colors to its sprite.
   Layout inferred from the opacity, slot and color accesses. */
struct Sprite {
    u8 pad[0x74];
    u32 colors[4];

    void tint(u32 c)
    {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
    void tint(u32 c0, u32 c1, u32 c2, u32 c3)
    {
        colors[0] = c0;
        colors[1] = c1;
        colors[2] = c2;
        colors[3] = c3;
    }
};
struct Slot {
    Sprite *sprite;
    u8 r, g, b, a;
    u32 colors[3];
    bool single;
};
struct Image {
    u8 pad[0x84];
    f32 opacity;
};
struct Group {
    void *layout;
    s32 unk4;
    Slot *slots;
};

extern "C" Image *Layout_getPicture(Group *, s32);

extern "C" void Layout_setPictureOpacity(Group *g, s32 index, u8 scaled, f32 opacity)
{
    if (scaled) {
        f32 value = opacity * Layout_getPicture(g, index)->opacity;
        g->slots[index].a = (s32)(value * 127.0f);
    } else {
        g->slots[index].a = (s32)(opacity * 127.0f);
    }

    u32 c = (u32)g->slots[index].r;
    c = c + (g->slots[index].g << 8);
    c = c + (g->slots[index].b << 16);
    c = c + (g->slots[index].a << 24);
    if (g->slots[index].single) {
        g->slots[index].sprite->tint(c);
    } else {
        c = (s32)(opacity * 128.0f) << 24;
        for (s32 i = 0; i < 4; ++i) {
            /* matching device: name the scaled index before the slot base to keep the addition order. */
            u32 *colors = ((Slot *)(index * sizeof(Slot) + (u32)g->slots))->colors;
            colors[i] = (colors[i] << 8 >> 8) + c;
        }
        g->slots[index].sprite->tint(c, g->slots[index].colors[0], g->slots[index].colors[1], g->slots[index].colors[2]);
    }
}
