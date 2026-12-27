#include "common.h"

/* The 24-byte stride and four byte loads suggest an RGBA entry. */
typedef struct {
    u32 *words;
    u8 r, g, b, a;
    u32 colors[3];
    _Bool changed;
} Entry;
typedef struct { u32 pad[2]; Entry *entries; } Model;

void Layout_setPictureColor(Model *m, s32 i, u8 scale, f32 x, f32 y, f32 z)
{
    s32 r = (s32)x;
    s32 g = (s32)y;
    s32 b = (s32)z;
    /* matching device: retain the byte offset in t6 for all three writes. */
    register u32 offset asm("t6");
    Entry *first;
    /* matching device: calculate the first entry separately on the two paths. */
    if (scale) {
        r = (s32)(x * 127.0f);
        g = (s32)(y * 127.0f);
        b = (s32)(z * 127.0f);
        offset = i * sizeof(Entry);
        first = (Entry *)(offset + (u32)m->entries);
    } else {
        offset = i * sizeof(Entry);
        first = (Entry *)(offset + (u32)m->entries);
    }
    first->r = r;
    ((Entry *)(offset + (u32)m->entries))->g = g;

    /* matching device: load the final table base into t7 before reusing it for the stride. */
    register Entry *table asm("t7") = m->entries;
    asm("" : "+r"(table));
    Entry *blue = (Entry *)(offset + (u32)table);

    /* matching device: materialize the stride ahead of the blue store. */
    register u32 stride asm("t7") = sizeof(Entry);
    asm("" : : "r"(stride));
    blue->b = b;

    /* matching device: finish the byte writes before reading the complete color. */
    asm("" : "+r"(stride) : : "memory");
    Entry *p = (Entry *)(i * stride + (u32)m->entries);
    u32 *dst = p->words;
    u32 color = p->r + (p->g << 8) + (p->b << 16) + ((u32)p->a << 24);

    p->changed = 1;
    dst[29] = color;
    dst[30] = color;
    dst[31] = color;
    dst[32] = color;
}
