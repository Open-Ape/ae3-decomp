/* matching device: -fno-optimize-sibling-calls keeps the frame around the last call. */
#include "m2c_ee_packed.h"

/* Debug display switches. D_006354E0 turns all of them off. */
extern u8 D_006354E0, D_006354E1, D_006354E6, D_006354E7, D_006354E9;
extern u8 D_006354EB, D_006354ED, D_006354EE, D_006354F6, D_006354F8;

struct NavGraph;
extern NavGraph *D_00647B80, *D_00647B84;

/* Partial layout. Field names are placeholders. */
struct Stage {
    u8 pad[0x28];
    void *field28;
};
extern Stage *D_00649434;
extern u8 D_006E7450[];

extern "C" {
void func_00288798();
void func_002402CC();
void func_002874B4(void *);
void func_00290768();
void func_00285848(bool);
void func_00238C60();
void func_0021E70C(NavGraph *, s128 offset, s128 color);
/* NavGraph::dispErrNavigation(simd::Vector, simd::Vector) */
void _ZN8NavGraph17dispErrNavigationEN4simd6VectorES1_(NavGraph *, s128, s128);
void func_0024B828(void *);
}

static inline bool shown(u8 &flag) { return flag && !D_006354E0; }
static inline bool eitherShown(u8 &a, u8 &b) { return (a || b) && !D_006354E0; }

/* matching device: one ppacw joins the low words of two floats without a conversion. */
static inline s128 pair(f32 high, f32 low)
{
    s128 lanes;
    __asm__("ppacw %0,%1,%2" : "=r"(lanes) : "r"(high), "r"(low));
    return lanes;
}

/* The vector {x, y, z, w}. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_ppacw(pair(w, z), pair(y, x)); }

/* matching device: the wrappers take the color first, because retail builds it before the offset. */
static inline void drawCells(NavGraph *graph, s128 color, s128 offset)
{
    func_0021E70C(graph, offset, color);
}

static inline void drawErrors(NavGraph *graph, s128 color, s128 offset)
{
    _ZN8NavGraph17dispErrNavigationEN4simd6VectorES1_(graph, offset, color);
}

/* Runs the per-frame debug displays that are switched on. */
extern "C" void func_004F0CFC()
{
    if (!D_006354F6) {
        func_00288798();
        func_002402CC();
    }
    func_002874B4(D_00649434->field28);
    func_00290768();
    if (eitherShown(D_006354ED, D_006354E1))
        func_00285848(shown(D_006354EE));
    if (shown(D_006354EB))
        func_00238C60();
    if (shown(D_006354E6)) {
        if (shown(D_006354E7))
            drawCells(D_00647B80, vec4(0.0f, 1.0f, 0.0f, 0.5f), vec4(0.0f, 0.0f, 0.0f, 1.0f));
        if (shown(D_006354E9))
            drawCells(D_00647B84, vec4(0.0f, 1.0f, 0.0f, 0.5f), vec4(0.0f, 0.0f, 0.0f, 1.0f));
    }
    if (D_006354F8) {
        if (shown(D_006354E7))
            drawErrors(D_00647B80, vec4(1.0f, 0.0f, 0.0f, 0.5f), vec4(0.0f, 1.0f, 0.0f, 0.5f));
        if (shown(D_006354E9))
            drawErrors(D_00647B84, vec4(1.0f, 0.0f, 0.0f, 0.5f), vec4(0.0f, 1.0f, 0.0f, 0.5f));
    }
    func_0024B828(D_006E7450);
}
