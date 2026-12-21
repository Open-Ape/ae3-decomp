/* matching device: -fforce-addr keeps both halves relative to the object. */
#include "common.h"
#include "mmi.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the three gaps before shifting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" u128 func_0044BD80(u128, s32, f32);

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

/* A name occupies two quadwords, compared one half at a time. */
struct Name {
    u128 lo, hi;
    bool empty() const { return EQ128_ZERO(lo) && EQ128_ZERO(hi); }
    int differs(const Name &n) const
    {
        bool same = EQ128(lo, n.lo) && EQ128(hi, n.hi);
        return !same;
    }
};

struct Target {
    u8 pad0[0x30];
    u8 enabled;
    u8 pad31[0xFC - 0x31];
    void *handle;
};

/* Offsets inferred from the target, interpolation and input calls. */
struct Object {
    u8 pad0[0x80];
    Target *target;
    u8 pad84[0xD0 - 0x84];
    u8 *trigger;
    void *first;
    void *last;
    void *fieldDC, *track;
    s32 state;
    u8 padE8[8];
    Name key;
    f32 time;
    u8 manual;
    u8 pad115[11];
    Vec4 angles;
};

struct Lane { Vec4 *p; int i; };
static inline f32 ReadY(const Vec4 &v)
{
    u128 t;
    /* matching device: read the fixed Y lane without another component reference. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(4), "r"(v.q));
    f32 f;
    /* matching device: transfer the selected low word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}
static inline f32 ReadYPlus(Vec4 &v, Vec4 *&address)
{
    /* matching device: keep the positive Y byte offset in t5. */
    register s32 i asm("t5") = 4;
    Vec4 *ptr = &v;

    /* matching device: shift the vector into t7 before extracting the low word. */
    register u128 t asm("t7");
    /* matching device: keep the shift after the input load. */
    asm volatile("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i), "r"(v.q));
    f32 f;
    /* matching device: transfer the selected low word and keep the pointer live. */
    asm("sll %0,%2,0" : "=r"(f), "+r"(ptr) : "r"(t));
    address = ptr;
    return f;
}

struct Input {
    u8 pad[0x18];
    u32 buttons;
};

extern "C" {
extern const Name D_0073FD10;
extern u128 D_0073FD30;
extern Input D_006496F8;
s32 func_00525304(void *, void *, s32);
void func_00524E64(Object *);
void func_0037A738(f32 *, f32);
f32 func_0023CAE8(void *, s32);
void func_0037A6FC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0023C898(void *, f32);
s32 func_0038A57C(void *);
void func_0020AF68(Object *);
void func_0038A5E8(void *, u128, f32);
}

extern "C" void func_00524B44(Object *self)
{
    self->target->enabled = 1;
    void *last = self->last;
    func_00525304(self->first, last, 0);
    if (self->key.differs(D_0073FD10))
        func_00524E64(self);
    if (!self->key.empty()) {
        void *handle = self->target->handle;
        if (handle) {
            func_0037A738(&self->time, 1.0f);
            func_0037A6FC(&self->time, func_0023CAE8(handle, 0));
            func_0023C898(handle, func_0037A6E4(&self->time));
        }
    }
    switch (self->state) {
    case 0:
        if (*self->trigger) {
            self->state = 1;
            func_0038A5E8(self->track, D_0073FD30, 0.4f);
        }
        break;
    case 1:
        if (func_0038A57C(self->track)) {
            func_0020AF68(self);
            return;
        }
        break;
    }
    if (self->manual) {
        Input *pad = &D_006496F8;
        /* matching device: form the pad base before taking the button address. */
        asm("" : "+r"(pad));
        u32 *buttons = &pad->buttons;
        const f32 step = 0.06283184886f;
        /* matching device: retain separate read and write references for both Y updates. */
        Lane readUp, writeUp, readDown, writeDown;
        /* matching device: share the Y index between the two branches. */
        register s32 axis asm("t4") = 1;

        if (*buttons & 0x20) {
            f32 value = ReadY(self->angles);
            readUp.p = &self->angles;
            readUp.i = axis;
            writeUp.p = &self->angles;
            writeUp.i = axis;
            self->angles.q = func_0044BD80(self->angles.q, 1, value - step);
        } else if (*buttons & 0x10) {
            Vec4 *ptr;
            f32 value = ReadYPlus(self->angles, ptr);
            readDown.p = ptr;
            /* matching device: keep the pointer store ahead of the index. */
            ((volatile Lane &)writeDown).p = ptr;
            ((volatile Lane &)readDown).i = axis;
            writeDown.i = axis;
            self->angles.q = func_0044BD80(self->angles.q, 1, value + step);
        }
        s32 left;
        /* matching device: retain the zero predicate for the opposite direction. */
        asm("sltu %0,$0,%1" : "=r"(left) : "r"(*buttons & 4));
        if (left)
            self->angles[0] = (f32)self->angles[0] - step;
        else if (*buttons & 8)
            self->angles[0] = (f32)self->angles[0] + step;
    }
}
