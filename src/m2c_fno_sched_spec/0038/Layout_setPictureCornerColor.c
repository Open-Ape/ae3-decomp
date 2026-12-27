/* matching device: -fno-sched-spec keeps the color conversion ahead of the entry lookup. */
#include "common.h"

/* The stride and the access at +8 suggest three packed color slots. */
typedef struct {
    u32 *words;
    u8 r, g, b, a;
    u32 colors[3];
    _Bool changed;
} Entry;
typedef struct { u32 pad[2]; Entry *entries; } Model;

void Layout_setPictureCornerColor(Model *m, s32 i, s32 slot, u8 scale, f32 x, f32 y, f32 z)
{
    u8 color[4];
    /* matching device: hold the converted components separately until their byte stores. */
    register s32 r asm("t7") = (s32)x;
    register s32 g asm("t6") = (s32)y;
    register s32 b asm("t5") = (s32)z;
    if (scale) {
        g = (s32)(y * 128.0f);
        r = (s32)(x * 128.0f);
        b = (s32)(z * 128.0f);
    }
    color[0] = r;
    /* matching device: reuse the red register for the entry stride. */
    register s32 stride asm("t7") = sizeof(Entry);
    color[1] = g;
    color[2] = b;
    /* matching device: finish the byte stores before indexing the table. */
    asm("" : : "r"(stride) : "memory");
    Entry *p = (Entry *)(i * sizeof(Entry) + (u32)m->entries);
    color[3] = p->a;
    /* matching device: keep the packed color table in a2. */
    register u32 *table asm("a2") = p->colors;

    if (!slot) {
        m->entries[i].r = color[0];
        m->entries[i].g = color[1];
        m->entries[i].b = color[2];
    } else {
        u32 *dest = (u32 *)((slot << 2) + (u32)table) - 1;

        *dest = 0;
        *dest += color[0];
        *dest += (u32)color[1] << 8;
        *dest += (u32)color[2] << 16;
        *dest += (u32)color[3] << 24;
    }
}
