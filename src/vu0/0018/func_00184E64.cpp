/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
#include "common.h"

typedef int v4si __attribute__((mode(V4SI)));
typedef float v4sf __attribute__((vector_size(16)));

struct Point {
    v4sf start, offset;
};

extern "C" {
extern s8 D_0072C6C8;
extern void *D_0072C6E0[];
extern char D_006CFFF0[];
void func_002478EC(void **);
void func_00248AF4(s32 *, s32);
void func_00248B10(s32 *, s32);
void func_00247A9C(void *, v4sf, v4si, v4sf, v4si);
void func_002479C8(void *, v4sf, const char *, s32);

static inline void *context()
{
    if (!D_0072C6C8) {
        func_002478EC(D_0072C6E0);
        D_0072C6C8 = 1;
    }
    return D_0072C6E0;
}

/* matching device: specialize the two loops for each fixed count. */
static inline __attribute__((always_inline)) void drawSegments(Point *points, int count)
{
    void *ctx = context();
    func_00248AF4((s32 *)ctx, 1);
    func_00248B10((s32 *)ctx, 1);
    for (int i = 0; i < count; ++i) {
        f32 zero = 0.0f, one = 1.0f;
        v4sf pos = points[i].start;
        v4sf end = __builtin_mips5900_vadd(15, pos, points[i].offset, pos);
        /* matching device: keep endZW in the outgoing argument register. */
        register v4si endZW asm("t0");
        /* matching device: pack floating-point lane bits in a general register. */
        asm("ppacw %0,%1,%2" : "=r"(endZW) : "r"(one), "r"(one));
        v4si endXY;
        /* matching device: pack floating-point lane bits in a general register. */
        asm("ppacw %0,%1,%2" : "=r"(endXY) : "r"(zero), "r"(zero));
        v4si startXY;
        /* matching device: pack floating-point lane bits in a general register. */
        asm("ppacw %0,%1,%2" : "=r"(startXY) : "r"(zero), "r"(one));
        /* matching device: keep startZW in the outgoing argument register. */
        register v4si startZW asm("a2");
        /* matching device: pack floating-point lane bits in a general register. */
        asm("ppacw %0,%1,%2" : "=r"(startZW) : "r"(one), "r"(zero));
        v4si second = __builtin_mips5900_ppacw(endZW, endXY);
        v4si first = __builtin_mips5900_ppacw(startZW, startXY);
        func_00247A9C(ctx, pos, first, end, second);
    }
    for (int i = 0; i < count; ++i)
        func_002479C8(ctx, points[i].start, D_006CFFF0, i);
}

void func_00184E64(Point *points)
{
    drawSegments(points, 3);
}

void func_00185A5C(Point *points)
{
    drawSegments(points, 12);
}
}
