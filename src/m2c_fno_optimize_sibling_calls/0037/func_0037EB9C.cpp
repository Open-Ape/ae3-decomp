#include "common.h"
#include "mmi.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack the scalar words in pairs before combining them. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 First(s128 v)
{
    /* matching device: transfer the low word through t7 without a numeric conversion. */
    register f32 x asm("t7");
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* The label layout follows the frame counter and the paired name tests. */
struct Model {
    u8 pad[0x30];
    u8 visible;
    u8 gap[0xCB];
    void *handle;
};
struct Owner {
    Model *model;
    s32 frame;
    f32 time;
    u8 gap[0x19C];
    void *controller;
    u8 gap1AC[5], enabled;
};
struct Label {
    Owner *owner;
    u8 gap[0x2C];
    s128 name[2];
};
struct Channel { u8 gap[0x80]; s128 value; };

extern "C" {
extern const char D_00719FE8[];
void Timer_advance(f32 *, f32);
void func_0037B064(void **);
Channel *func_0037B2D4(void **, const char *);
void func_0023C898(void *, f32);
s32 func_0037F044(Label *);
f32 func_0037EFCC(Label *);
f32 func_0037F008(Label *);
void func_0038A5D0(Channel *, s128);

/* matching device: -fno-optimize-sibling-calls preserves the common exit after updating the channel. */
void func_0037EB9C(Label *p)
{
    ++p->owner->frame;
    Timer_advance(&p->owner->time, 1.0f);
    if (p->owner->frame == 1)
        p->owner->model->visible = 1;
    func_0037B064(&p->owner->controller);
    void *handle = p->owner->model->handle;
    if (handle) {
        s32 empty = EQ128_ZERO(p->name[0]) && EQ128_ZERO(p->name[1]);
        if (!(u8)empty)
            func_0023C898(handle, First(func_0037B2D4(&p->owner->controller, D_00719FE8)->value));
    }
    if (!p->owner->enabled)
        return;
    handle = p->owner->model->handle;
    if (!handle)
        return;
    if (func_0037F044(p)) {
        f32 a = func_0037EFCC(p);
        func_0023C898(handle, a - func_0037F008(p));
        s128 v = Pack(0, 0, 0, 1);
        func_0038A5D0(func_0037B2D4(&p->owner->controller, D_00719FE8), v);
    } else if (func_0037EFCC(p) < 0.0f) {
        f32 a = func_0037EFCC(p);
        func_0023C898(handle, a + func_0037F008(p));
        s128 v = Pack(func_0037EFCC(p), 0, 0, 1);
        func_0038A5D0(func_0037B2D4(&p->owner->controller, D_00719FE8), v);
    }
}
}
