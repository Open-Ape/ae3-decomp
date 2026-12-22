/* Draws the debug markers of the current camera: its two points and the two weighted targets. */
/* matching device: -mvu0-use-vf1-vf31 for the vector sum. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* The four points and the two weights follow the drawing calls. */
struct Camera {
    u8 pad[0xA0];
    Vec eye, focus;
    Vec eyeTarget, focusTarget;
    f32 eyeWeight, focusWeight;
};

struct Painter { void *unk0; };

extern "C" {
extern Camera *D_006302D0;
extern Vec D_00649200, D_00649220, D_00649240;
extern Vec D_006492B0, D_006492C0, D_006492E0;
extern const char D_006BA3F0[];
extern s8 D_0072C6C8;
extern Painter D_0072C6E0;
Camera *func_0020BA94();
void func_002478EC(Painter *);
void func_00247918(Painter *, Vec, const char *, s32);
void func_00247A9C(Painter *, Vec, Vec, Vec, Vec);
void func_00247D84(Painter *, Vec, Vec, f32);
s32 sprintf(char *, const char *, ...);
}

static inline Painter *painter()
{
    if (!D_0072C6C8) {
        func_002478EC(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    return &D_0072C6E0;
}

static inline Vec makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float words in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec add(const Vec &a, const Vec &b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline void drawLine(Painter *out, const Vec &from, const Vec &fromColor, const Vec &to, const Vec &toColor)
{
    /* matching device: the end point is read first so that the start point loads ahead of it. */
    Vec end = to;
    Vec start = from;
    func_00247A9C(out, start, fromColor, end, toColor);
}

extern "C" void func_0010F9FC()
{
    char text[256];
    Painter *out = painter();
    Camera *active = func_0020BA94();
    if (active != D_006302D0) {
        func_00247D84(out, D_006302D0->eye, D_00649200, 1.0f);
        func_00247D84(out, D_006302D0->focus, D_00649220, 1.0f);
    } else {
        func_00247D84(out, active->focus, D_00649240, 0.5f);
    }
    if (D_006302D0->eyeWeight > 0.2f) {
        func_00247D84(out, D_006302D0->eyeTarget, D_006492B0, 1.0f);
        drawLine(out, D_006302D0->eye, D_00649200, D_006302D0->eyeTarget, D_006492B0);
        sprintf(text, D_006BA3F0, D_006302D0->eyeWeight);
        func_00247918(out, add(D_006302D0->eyeTarget, makeVec(0.0f, 2.0f, 0.0f, 0.0f)), text, -1);
    }
    if (D_006302D0->focusWeight > 0.2f) {
        func_00247D84(out, D_006302D0->focusTarget, D_006492C0, 1.0f);
        drawLine(out, D_006302D0->focus, D_00649220, D_006302D0->focusTarget, D_006492E0);
        sprintf(text, D_006BA3F0, D_006302D0->focusWeight);
        func_00247918(out, add(D_006302D0->focusTarget, makeVec(0.0f, 2.0f, 0.0f, 0.0f)), text, -1);
    }
}
