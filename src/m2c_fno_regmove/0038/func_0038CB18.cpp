/* matching device: -fno-regmove keeps the two lane transfers independent. */
#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 word;
    f32 value;
    /* matching device: wait three cycles before setting the EE shift register. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
        : "=r"(word) : "0"(i * 4), "r"(p->q));
    /* matching device: only the first lane reuses the source register for the scalar copy. */
    if (i == 0)
        asm("sll %0,%1,0" : "=r"(value) : "0"(word));
    else
        asm("sll %0,%1,0" : "=r"(value) : "r"(word));
    return value;
}

/* Layout inferred from the pointer at 4 and vector at 0x20. */
struct State {
    u32 pad;
    void *owner;
    u8 gap[0x18];
    Vec4 pos;
};

extern "C" void func_0038EBB8(void *, f32, f32);

extern "C" void func_0038CB18(State *self, u128 value)
{
    self->pos.q = value;
    ElemRef y = self->pos[1];
    func_0038EBB8(self->owner, self->pos[0], y);
}
