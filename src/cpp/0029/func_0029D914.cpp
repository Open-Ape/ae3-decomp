#include "common.h"

struct CursorPoint;

struct CursorLane {
    CursorPoint *p;
    s32 i;
    CursorLane(CursorPoint *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct CursorPoint {
    u128 q;
    CursorLane operator[](s32 i) { return CursorLane(this, i); }
};

inline CursorLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

typedef int v4si __attribute__((vector_size(16)));
struct Group;
struct Cursor;
extern "C" {
extern Cursor *D_006925D4;
void func_0038C44C(Cursor *, f32, f32, f32);
u128 func_0038EE1C(Group *, s32, s32);
}

extern "C" void func_0029D914(s32 object, s32 index, v4si position, f32 duration)
{
    CursorPoint offset, base;
    /* matching device: take the result address before the lookup. */
    CursorPoint &point = base;

    offset.q = (u128)position;
    point.q = func_0038EE1C((Group *)object, index, 4);
    func_0038C44C(D_006925D4, point[0] + offset[0], point[1] + offset[1], duration);
}
