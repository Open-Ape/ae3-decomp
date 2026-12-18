/* matching device: -fforce-addr keeps the address calculation separate. */
#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef() {}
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

struct Item {
    u8 pad[0x48];
    void *source;
    void *target;
    u8 pad50[8];
    s32 keys[2];
    s32 index;
};
extern "C" {
s32 func_0038C44C(void *, f32, f32, f32);
s128 func_0038EE1C(void *, s32, s32);
void func_0038EBB8(void *, f32, f32);
void func_0044BDCC(ElemRef *, Vec4 *, s32);
f32 func_0044BD5C(u128, s32);
}

extern "C" void func_002A7B84(Item **self, f32 x, f32 yScale)
{
    Vec4 p;
    Item *obj = *self;
    func_0038EBB8(obj->source, x, yScale);
    p.q = func_0038EE1C(obj->source, ((s32 *)obj)[obj->index + 22], 0);
    ElemRef y;
    func_0044BDCC(&y, &p, 1);
    f32 h = func_0044BD5C(y.p->q, y.i) + 0.02f;
    func_0038C44C(obj->target, p[0] + 0.05f, h, 1.0f);
}
