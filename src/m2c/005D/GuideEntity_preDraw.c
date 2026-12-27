#include "common.h"
#include "game/entity/GuideEntity.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

s32 SceneCamera_isVisible(void *, Vec, f32 *);
Vec SceneCamera_toScreen(void *, Vec);
void *stageFiles_getDirectory(void);
void guide_updateOpacity(void);
f32 guide_getOpacity(void);
void drawDebugTextAt(Vec, const void *, void *);
void Layout_setFlags(void *, s32);
void Layout_setOpacity(void *, f32, u8);
void Layout_setOffset(void **, f32, f32);
void Layout_setPlaceFrame(void **, f32);
void Layout_setOpacityFrame(void **, f32);
void Layout_setTextureFrame(void **, f32);
void Layout_setScaleFrame(void **, f32, f32, f32);
extern void *D_0064943C;
extern char D_007187B0[];

static inline Vec point(Vec v)
{
    Words packed;
    f32 w = 1.0f;
    /* matching device: insert a floating-point W lane in a packed vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(packed) : "r"(w), "r"(v));
    packed = __builtin_mips5900_prot3w(packed);
    return (Vec)__builtin_mips5900_pcpyld((Pair)packed, (Pair)v);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the low word without spilling the vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 clamp(f32 value)
{
    f32 out;
    /* matching device: use the EE floating-point lower bound. */
    __asm__("max.s %0,%1,%2" : "=f"(out) : "f"(value), "f"(0.0f));
    /* matching device: use the EE floating-point upper bound. */
    __asm__("min.s %0,%1,%2" : "=f"(value) : "f"(out), "f"(1.0f));
    return value;
}

void GuideEntity_preDraw(GuideEntity *self)
{
    drawDebugTextAt(*(Vec *)&self->transform.position, D_007187B0, stageFiles_getDirectory());
    if (self->sign) {
        f32 range;
        Layout_setFlags(self->sign, 8);
        Layout_setPlaceFrame(self->sign, self->time);
        Layout_setTextureFrame(self->sign, self->time);
        Layout_setScaleFrame(self->sign, self->time, 1.0f, 1.0f);
        Layout_setOpacityFrame(self->sign, self->time);
        range = 100.0f;
        if (SceneCamera_isVisible(D_0064943C, point(*(Vec *)&self->transform.position), &range)) {
            f32 alpha = 1.0f;
            f32 half = 0.5f;
            Vec v = SceneCamera_toScreen(D_0064943C, point(*(Vec *)&self->transform.position));
            /* matching device: retain the projected coordinate in f20. */
            register f32 x asm("$f20") = low(v);
            x *= half;
            Layout_setOffset(self->sign, x, low((Vec)__builtin_mips5900_prot3w((Words)v)) * half);
            /* matching device: keep the coordinate update after the call. */
            __asm__ volatile ("" ::: "memory");
            /* matching device: preserve x across the display update. */
            __asm__("" : "+f"(x));
            x += half;
            f32 coordinate = x;
            if (coordinate < 0.3f)
                alpha = coordinate * 3.333333f;
            else if (coordinate > 0.7f)
                alpha -= (coordinate - 0.7f) * 3.333333f;
            alpha *= guide_getOpacity();
            alpha = clamp(alpha);
            Layout_setOpacity(self->sign, alpha, 0);
        } else {
            Layout_setOpacity(self->sign, 0.0f, 0);
        }
    }
    if ((u8)self->f118)
        guide_updateOpacity();
}
