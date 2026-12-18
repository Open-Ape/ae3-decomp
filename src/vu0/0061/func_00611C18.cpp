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
struct Task {
    u8 pad[0x14];
    u8 *data;
    u8 pad18[0x28];
    f32 timer;
};
struct Event {
    void *table;
    u8 pad[0x3C];
    f32 timer;
    s32 mode;
    bool flag;
};

extern char D_0071C9E0[], D_006B6E90[];
extern "C" {
u128 func_0037A948();
f32 func_004748AC(Vec, Vec);
void func_0020BD78(void *, s32, f32);
Name func_0035AB88(const char *);
void func_00378100(Event *, const Name *);
void func_003781D0(void *, void *);
void func_0037A6DC(f32 *, f32);
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
}

/* matching device: share the event setup and pass the address of the name copy. */
static inline void notify(Task *self)
{
    Event *e = (Event *)operator new(0x50);
    const Name &key = func_0035AB88(D_0071C9E0);
    func_00378100(e, &key);
    e->table = D_006B6E90;
    func_0037A6DC(&e->timer, 0.0f);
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

extern "C" void func_00611C18(Task *self)
{
    func_0037A738(&self->timer, 1.0f);
    if (func_0037A6E4(&self->timer) > 0.1f) {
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
