/* matching device: -fforce-addr keeps the vector address in a saved register. */
#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Obj {
    void *target;
    void *source;
    s32 index;
    s32 pad;
    s32 keys[2];
};

struct Offsets { f32 x[2]; };
extern "C" {
extern Offsets D_0071E0F0;
s32 func_0038C44C(void *, f32, f32, f32);
s128 func_0038EE1C(void *, s32, s32);
}

extern "C" void func_0038CB90(Obj *obj, s32 index, f32 scale)
{
    Offsets offset = D_0071E0F0;
    Vec4 p;
    Vec4 *ptr = &p;
    /* matching device: form the vector address before the lookup call. */
    __asm__("" : "+r"(ptr));
    obj->index = index;
    p.q = func_0038EE1C(obj->source, obj->keys[index], 0);
    func_0038C44C(obj->target, p[0] + offset.x[obj->index], p[1] + 0.02f, scale);
}
