/* matching device: -mvu0-use-vf1-vf31 enables the position subtraction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: preserve the high pair and insert a float into Y */
static inline Vec setY(Vec input, f32 y)
{
    s128 v = (s128)input;
    s128 hi = m2c_ee_pcpyud(v, v);
    s128 lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "0"(v));
    return (Vec)m2c_ee_pcpyld(hi, lo);
}

/* matching device: preserve the FPU square-root latency */
static inline f32 root(f32 x)
{
    f32 r;
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x) : "a1");
    return r;
}

/* Layouts inferred from the name constructor, timer calls and field offsets. */
struct Name { u128 a, b; };
struct VWaitingForTouchState_006B6E30 {
    u8 pad[0x14];
    u8 *data;
    u8 pad18[0x28];
    f32 timer;
};
struct EntityState {
    void *table;
    u8 pad[0x3C];
    f32 timer;
    s32 mode;
    bool flag;
};

extern char D_0071C9E0[], VWaitingForEscape_006B6E90_vtable[];
extern "C" {
u128 func_0037A948();
f32 func_004748AC(Vec, Vec);
void func_0020BD78(void *, s32, f32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name *);
void func_003781D0(void *, void *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
}

/* matching device: share the event setup and pass the address of the name copy. */
static inline void notify(VWaitingForTouchState_006B6E30 *self)
{
    EntityState *e = (EntityState *)operator new(0x50);
    const Name &key = Octaword_fromText(D_0071C9E0);
    EntityState_construct_base(e, &key);
    e->table = VWaitingForEscape_006B6E90_vtable;
    Timer_set(&e->timer, 0.0f);
    e->mode = -2;
    e->flag = false;
    func_003781D0(self, e);
}

/* matching device: carry the cleared index out of the distance test. */
static inline bool inRange(u8 *p, int &index)
{
    Vec target = setY((Vec)func_0037A948(), 8.0f);
    Vec d = __builtin_mips5900_vsub(15, target, *(Vec *)(p + 0x30), target);
    f32 distance = root(func_004748AC(d, d));
    /* matching device: clear the outgoing index after sqrt.s and before the radius load. */
    register int zero asm("a1");
    __asm__("move %0,$0" : "=r"(zero) : "f"(distance) : "memory");
    index = zero;
    return distance < *(f32 *)(p + 0xC0);
}

extern "C" void VWaitingForTouchState_006B6E30_onUpdate(VWaitingForTouchState_006B6E30 *self)
{
    Timer_advance(&self->timer, 1.0f);
    if (Timer_get(&self->timer) > 0.1f) {
        int index;
        if (inRange(self->data, index)) {
            func_0020BD78(self->data + 0x80, index, *(f32 *)(self->data + 0x260));
            notify(self);
        }
    } else if (self->data[0x33C]) {
        self->data[0x33C] = 0;
        notify(self);
    }
}
