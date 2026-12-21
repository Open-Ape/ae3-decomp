/* matching device: -fforce-addr keeps name accesses relative to the owner. */
#include "common.h"
#include "mmi.h"

struct Name {
    /* matching device: order both key loads after the empty-name stores. */
    volatile s128 a, b;
    int nonempty(volatile Name &zero) const
    {
        s128 z;
        int empty;
        /* matching device: clear the quadword and predicate before either store. */
        asm("por %0,$0,$0\n\tmove %1,$0" : "=r"(z), "=r"(empty));

        zero.a = z;
        zero.b = z;
        if (EQ128_ZERO(a))
            empty = EQ128_ZERO(b) != 0;
        return empty ^ 1;
    }
    int nonempty() const
    {
        bool empty = EQ128_ZERO(a) && EQ128_ZERO(b);
        return !empty;
    }
};

/* Field names inferred from the state transition and timer accesses. */
struct Model {
    u8 pad[0xFC];
    void *handle;
};

struct Owner {
    u8 pad0[0x80];
    f32 time;
    u8 pad84[0x1C0 - 0x84];
    Name key;
    u8 pad1E0[0x364 - 0x1E0];
    f32 limit;
    u8 pad368[3];
    u8 enabled;
    u8 pad36C[0x540 - 0x36C];
    Model *model;
    u8 pad544[0x680 - 0x544];
    u8 finished;
};

struct Action {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x40 - 0x18];
    u8 started;
    f32 elapsed;
    s32 field48;
    f32 time;
};

extern "C" {
void func_0037A738(f32 *, f32);
void func_00378D5C(void *);
f32 func_0037A6E4(f32 *);
void func_0020AF68(Owner *);
void **_Znwj(u32);
void func_0035AB88(Name *, const char *);
void func_00378100(void **, const Name *);
void func_003781D0(Action *, void **);
void func_0023C898(void *, f32);
f32 func_0023CAE8(void *, s32);
void func_0037A6DC(f32 *, f32);
extern char D_007163D8[];
extern u8 D_006B4540[];
}

extern "C" void func_005C2364(Action *self)
{
    Name scratch;
    func_0037A738(&self->elapsed, 1.0f);
    func_00378D5C(&self->field48);
    if (!self->started)
        self->started = 1;

    f32 limit = self->owner->limit;
    if (limit > 0.0f && limit < 999.0f && func_0037A6E4(&self->elapsed) >= self->owner->limit) {
        Owner *owner = self->owner;
        if (owner->enabled) {
            /* matching device: preserve the two stores of the empty name. */
            volatile Name &zero = scratch;
            zero.a = 0;
            zero.b = 0;
            if (owner->key.nonempty())
                owner->finished = 1;
        }
        func_0020AF68(owner);
        void **next = _Znwj(0x40);
        func_0035AB88(&scratch, D_007163D8);
        func_00378100(next, &scratch);
        *next = D_006B4540;
        func_003781D0(self, next);
        return;
    }

    /* matching device: keep the same empty-name scratch space on this path. */
    volatile Name &zero = scratch;
    Owner *current = self->owner;
    /* matching device: allow the branches to load the owner in their delay slots. */
    while (0) {}
    if (current->key.nonempty(zero)) {
        func_0037A738(&self->time, 1.0f);
        Owner *owner = self->owner;
        f32 time = func_0037A6E4(&self->time);
        func_0023C898(owner->model->handle, time);
        owner->time = time;
        void *handle = self->owner->model->handle;
        time = func_0037A6E4(&self->time);
        if (time > func_0023CAE8(handle, 0)) {
            f32 clamped;
            func_0037A6DC(&clamped, func_0023CAE8(handle, 0));
            self->time = clamped;
        }
    }
}
