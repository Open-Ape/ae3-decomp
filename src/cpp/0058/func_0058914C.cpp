/* func_0058914C and func_00589208 are the complete and deleting destructors. */
#include "common.h"
#include "m2c_macros.h"

struct Pos { u16 x, y; };

extern "C" {
s32 func_001651E4(Pos *);
void func_0016525C(u16 *, s32);
void func_00351358(void *);
void func_003555C4(u8 *);
f32 func_003317FC(f32);
extern u8 D_006B1BC0[];
}

/* The member offsets are inferred from the two cleanup paths. */
struct B_0058914C {
    u8 pad4[0x1C];
    u8 *object;
    u8 pad24[0x2E];
    u8 enabled;
    u8 pad53[5];
    Pos entry;

    virtual void key();
    virtual ~B_0058914C();
};

/* matching device: issue the EE minimum without a conditional branch. */
static inline f32 Minimum(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

B_0058914C::~B_0058914C()
{
    B_0058914C *self = this;
    u8 *p = self->object;
    Pos *slot;
    if (self->enabled) {
        f32 minimum = Minimum(0.0f, 0.3f);
        M2C_FIELD(p, f32 *, 0x190) = M2C_FIELD(p, f32 *, 0x18C);
        M2C_FIELD(p, f32 *, 0x17C) = minimum;
        M2C_FIELD(p, f32 *, 0x194) = 0.0f;
        M2C_FIELD(p, f32 *, 0x180) = 0.3f;
        M2C_FIELD(p, f32 (**)(f32), 0x184) = func_003317FC;
        /* matching device: finish the field stores before forming the slot address. */
        __asm__ volatile("" ::: "memory");
        slot = &self->entry;
    } else {
        u8 *arg = p + 0x10;
        /* matching device: keep the entry calculation in the cleanup call delay slot. */
        __asm__ volatile("" ::: "memory");
        slot = &self->entry;
        func_003555C4(arg);
    }
    if (func_001651E4(slot)) {
        func_0016525C(&slot->x, 1);
    }
    *(void **)self = D_006B1BC0;
    func_00351358(self);
}
