/* matching device: -fforce-addr keeps both halves relative to the object. */
#include "game/entity/TutoControllerEntity.h"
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
typedef simd::Octaword Name;
static inline bool empty(const Name &name) { return EQ128_ZERO(name.lo) && EQ128_ZERO(name.hi); }
static inline int differs(const Name &name, const Name &n)
{
    bool same = EQ128(name.lo, n.lo) && EQ128(name.hi, n.hi);
    return !same;
}

struct Target {
    u8 pad0[0x30];
    u8 enabled;
    u8 pad31[0xFC - 0x31];
    void *handle;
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
void func_00524E64(TutoControllerEntity *);
void Timer_advance(f32 *, f32);
f32 func_0023CAE8(void *, s32);
void func_0037A6FC(f32 *, f32);
f32 Timer_get(f32 *);
void func_0023C898(void *, f32);
s32 func_0038A57C(void *);
void Entity_kill(Entity *);
void func_0038A5E8(void *, u128, f32);
}

extern "C" void TutoControllerEntity_update(TutoControllerEntity *self)
{
    ((Target *)self->model)->enabled = 1;
    void *last = self->lastTrack;
    func_00525304(self->firstTrack, last, 0);
    if (differs(self->motion, D_0073FD10))
        func_00524E64(self);
    if (!empty(self->motion)) {
        void *handle = ((Target *)self->model)->handle;
        if (handle) {
            Timer_advance(&self->time, 1.0f);
            func_0037A6FC(&self->time, func_0023CAE8(handle, 0));
            func_0023C898(handle, Timer_get(&self->time));
        }
    }
    switch (self->leaving) {
    case 0:
        if (*self->trigger) {
            self->leaving = 1;
            func_0038A5E8(self->positionTrack, D_0073FD30, 0.4f);
        }
        break;
    case 1:
        if (func_0038A57C(self->positionTrack)) {
            Entity_kill(self);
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
            f32 value = ReadY(*(Vec4 *)&self->angles);
            readUp.p = (Vec4 *)&self->angles;
            readUp.i = axis;
            writeUp.p = (Vec4 *)&self->angles;
            writeUp.i = axis;
            ((Vec4 *)&self->angles)->q = func_0044BD80(((Vec4 *)&self->angles)->q, 1, value - step);
        } else if (*buttons & 0x10) {
            Vec4 *ptr;
            f32 value = ReadYPlus(*(Vec4 *)&self->angles, ptr);
            readDown.p = ptr;
            /* matching device: keep the pointer store ahead of the index. */
            ((volatile Lane &)writeDown).p = ptr;
            ((volatile Lane &)readDown).i = axis;
            writeDown.i = axis;
            ((Vec4 *)&self->angles)->q = func_0044BD80(((Vec4 *)&self->angles)->q, 1, value + step);
        }
        s32 left;
        /* matching device: retain the zero predicate for the opposite direction. */
        asm("sltu %0,$0,%1" : "=r"(left) : "r"(*buttons & 4));
        if (left)
            (*(Vec4 *)&self->angles)[0] = (f32)(*(Vec4 *)&self->angles)[0] - step;
        else if (*buttons & 8)
            (*(Vec4 *)&self->angles)[0] = (f32)(*(Vec4 *)&self->angles)[0] + step;
    }
}
