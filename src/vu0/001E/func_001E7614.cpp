/* Puts a text at a place in pixels. Between the second frame and the frame settleFrame a text only moves if canMove is
   set. Without "fitted" the place is one of a screen of 448 lines, and is changed for a screen of 512 lines
   (D_00635480 is 1). A place that is nearly the old one is ignored. The Japanese version does neither of the two.
   Notes:
   - GetX is the game's one-line "sll x,x,0" lane helper; the y lane is rotated in with prot3w.
   - Near returns C++ bool (the andi 0xff on the && result).
   - The empty loop is a compiled-out debug trace (as FS_TRACE in func_001DB428): its LOOP_BEG/LOOP_END notes
     are a scheduling barrier between the two x-lane reads and the 0.01 load, which gives retail's order. */
#include "text_panel.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

#define TRACE() while (0) { }

static inline f32 GetX(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(v4si v) { return GetX(__builtin_mips5900_prot3w(v)); }

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" s32 D_00635480;

static inline bool Near(v4si a, v4si b)
{
    f32 ax = GetX(a);
    f32 bx = GetX(b);
    TRACE();
    f32 e = 0.01f;
    return __builtin_fabsf(ax - bx) < e
        && __builtin_fabsf(GetY(a) - GetY(b)) < e;
}

#ifdef VERSION_SCPS_15096
extern "C" void func_001E7614(TextLabel *self, v4si place)
{
    TextPanel *panel = self->panel;
    if (panel->frame >= 2 && panel->frame < panel->settleFrame && !panel->canMove)
        return;
    panel->place = (s128)place;
    panel->moved = true;
}
#else
extern "C" void func_001E7614(TextLabel *self, v4si place, u8 fitted)
{
    TextPanel *panel = self->panel;
    if (panel->frame >= 2 && panel->frame < panel->settleFrame && !panel->canMove)
        return;
    if (!fitted && D_00635480 == 1) {
        v4sf scale = (v4sf)Vec4(1.0f, 1.1428571f, 1.0f, 1.0f);
        place = (v4si)__builtin_mips5900_vmul(15, (v4sf)place, scale, scale);
    }
    if (!Near((v4si)panel->place, place)) {
        panel->place = (s128)place;
        panel->moved = true;
        panel->placeFrame = 0;
    }
}
#endif
