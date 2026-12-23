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
u128 func_0037A948();
f32 func_004748AC(s128, s128);
void func_001E1F5C(char *, u32);
s32 vsnprintf(char *, u32, const char *, va_list);
void func_002478EC(void *);
void func_00247918(void *, s128, const char *, s32);

void func_0037A598(s128 pos, const char *format, ...)
{
    char text[1024];
    if (isDebugDisplayOn() || D_006999B8) {
        Vec here = (Vec)func_0037A948();
        Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, here, here);
        if (__builtin_sqrtf(func_004748AC((s128)delta, (s128)delta)) < 800.0f) {
            func_001E1F5C(text, sizeof(text));
            va_list args;
            va_start(args, format);
            vsnprintf(text, sizeof(text), format, args);
            va_end(args);
            s128 point = Point(pos);
            if (!D_0072C6C8) {
                func_002478EC(D_0072C6E0);
                D_0072C6C8 = 1;
            }
            func_00247918(D_0072C6E0, point, text, -1);
        }
    }
}
}
