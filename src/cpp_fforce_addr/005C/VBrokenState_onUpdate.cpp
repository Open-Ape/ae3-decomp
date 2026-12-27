/* matching device: -fforce-addr keeps name accesses relative to the owner. */
#include "common.h"
#include "name_compare.h"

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
        if (emptyName(a))
            empty = emptyName(b) != 0;
        return empty ^ 1;
    }
    int nonempty() const
    {
        bool empty = emptyName(a) && emptyName(b);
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

struct VBrokenState {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x40 - 0x18];
    u8 started;
    f32 elapsed;
    s32 field48;
    f32 time;
};

extern "C" {
void Timer_advance(f32 *, f32);
void EntityOwnedEffectList_update(void *);
f32 Timer_get(f32 *);
void Entity_kill(Owner *);
void **_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void **, const Name *);
void EntityState_changeTo(VBrokenState *, void **);
void Animator_setFirstTime(void *, f32);
f32 Animator_getLength(void *, s32);
void Timer_set(f32 *, f32);
extern char D_007163D8[];
extern u8 VIdleState_vtable[];
}

extern "C" void VBrokenState_onUpdate(VBrokenState *self)
{
    Name scratch;
    Timer_advance(&self->elapsed, 1.0f);
    EntityOwnedEffectList_update(&self->field48);
    if (!self->started)
        self->started = 1;

    f32 limit = self->owner->limit;
    if (limit > 0.0f && limit < 999.0f && Timer_get(&self->elapsed) >= self->owner->limit) {
        Owner *owner = self->owner;
        if (owner->enabled) {
            /* matching device: preserve the two stores of the empty name. */
            volatile Name &zero = scratch;
            zero.a = 0;
            zero.b = 0;
            if (owner->key.nonempty())
                owner->finished = 1;
        }
        Entity_kill(owner);
        void **next = _Znwj(0x40);
        Octaword_fromText(&scratch, D_007163D8);
        EntityState_construct_base(next, &scratch);
        *next = VIdleState_vtable;
        EntityState_changeTo(self, next);
        return;
    }

    /* matching device: keep the same empty-name scratch space on this path. */
    volatile Name &zero = scratch;
    Owner *current = self->owner;
    /* matching device: allow the branches to load the owner in their delay slots. */
    while (0) {}
    if (current->key.nonempty(zero)) {
        Timer_advance(&self->time, 1.0f);
        Owner *owner = self->owner;
        f32 time = Timer_get(&self->time);
        Animator_setFirstTime(owner->model->handle, time);
        owner->time = time;
        void *handle = self->owner->model->handle;
        time = Timer_get(&self->time);
        if (time > Animator_getLength(handle, 0)) {
            f32 clamped;
            Timer_set(&clamped, Animator_getLength(handle, 0));
            self->time = clamped;
        }
    }
}
