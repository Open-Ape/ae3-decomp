#include "common.h"
#include <stdarg.h>

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: replace the last word with the homogeneous point coordinate. */
static inline s128 Point(s128 v)
{
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (s128)__builtin_mips5900_pcpyld((v2di)zw, (v2di)v);
}

/* matching device: -mvu0-use-vf1-vf31 for the vector difference. */
typedef float Vec __attribute__((vector_size(16)));

extern "C" {
extern s32 D_006999B8;
extern s8 D_0072C6C8;
extern char D_0072C6E0[];
s32 isDebugDisplayOn();
u128 getPlayerPosition();
f32 Vector_dot(s128, s128);
void clearBytes(char *, u32);
s32 vsnprintf(char *, u32, const char *, va_list);
void DbgDraw_construct(void *);
void DbgDraw_addTextWithDepth(void *, s128, const char *, s32);

/* Writes formatted text at a point in the stage while the debug display is on and the player is less than 800 units
 * away. */
void drawDebugTextAt(s128 pos, const char *format, ...)
{
    char text[1024];
    if (isDebugDisplayOn() || D_006999B8) {
        Vec here = (Vec)getPlayerPosition();
        Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, here, here);
        if (__builtin_sqrtf(Vector_dot((s128)delta, (s128)delta)) < 800.0f) {
            clearBytes(text, sizeof(text));
            va_list args;
            va_start(args, format);
            vsnprintf(text, sizeof(text), format, args);
            va_end(args);
            s128 point = Point(pos);
            if (!D_0072C6C8) {
                DbgDraw_construct(D_0072C6E0);
                D_0072C6C8 = 1;
            }
            DbgDraw_addTextWithDepth(D_0072C6E0, point, text, -1);
        }
    }
}
}
