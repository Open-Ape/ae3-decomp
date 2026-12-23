#include "common.h"

typedef struct {
    u8 pad[0xA0];
    void *items[3];
    u8 active;
    u8 padAD[3];
    s32 counter;
} GalleryItemEntity;

void func_0026B310(void *, s128, f32);
void func_0026B3A4(s32, s32);

typedef int v4si __attribute__((vector_size(16)));

static inline s128 scaleVector(f32 v)
{
    v4si xy, zw;
    /* matching device: pack the two equal low lanes. */
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(v));
    /* matching device: the upper pair holds the scale and a zero fourth lane. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(v));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: keep the absolute value in the FPU. */
static inline f32 magnitude(f32 x) { __asm__("abs.s %0,%1" : "=f"(x) : "f"(x)); return x; }

void GalleryItemEntity_preDraw(GalleryItemEntity *obj)
{
    s32 i;
    void **p;
    if (obj->active) {
        f32 factor = magnitude((f32)(15 - obj->counter)) * 0.1f + 1.0f;
        f32 alpha = 0.8f / (factor * factor);
        p = obj->items;
        for (i = 0; i < 3; ++i) {
            void *item = *p++;
            if (item)
                func_0026B310(item, scaleVector(1.0f), alpha);
        }
    } else {
        p = obj->items;
        for (i = 2; i >= 0; --i) {
            void *item = *p++;
            if (item)
                func_0026B3A4((s32)item, 0);
        }
    }
}
