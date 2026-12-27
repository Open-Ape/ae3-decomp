/* matching device: -mvu0-use-vf1-vf31 for the spawn position and -fforce-addr for owner loads. */
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name {
    s128 a, b;
    int nonempty(volatile Name &zero) const
    {
        s128 z;
        int empty;
        /* matching device: clear the quadword and predicate before either store. */
        asm("por %0,$0,$0\n\tmove %1,$0" : "=r"(z), "=r"(empty));

        zero.a = z;
        zero.b = z;
        if (emptyNameAsm4(a))
            empty = emptyNameAsm4(b) != 0;
        return empty ^ 1;
    }
    int nonempty() const
    {
        bool empty = emptyNameAsm4(a) && emptyNameAsm4(b);
        return !empty;
    }
};

struct Callback { void (**vt)(Callback *, s32); };
struct Model { u8 pad[0xFC]; void *handle; };
struct Effect { u8 pad[0x40]; s128 scale; };
struct Request {
    u8 header[0x10];
    Name key, extra;
};

/* Fields inferred from the break and idle transitions and animation updates. */
struct Owner {
    u8 pad0[0x80];
    f32 time;
    Callback callback;
    u8 pad88[0x140 - 0x88];
    Name notify;
    u8 pad160[0x40];
    Name animation;
    u8 pad1C0[0x20];
    Name effect;
    u8 pad200[0x40];
    Name spawn;
    u8 pad260[0x368 - 0x260];
    u8 flagA, flagB;
    u8 pad36A[6];
    f32 duration;
    u8 pad374[0x440 - 0x374];
    Name trigger;
    u8 pad460[0x21];
    u8 active;
    u8 pad482[14];
    s128 point;
    u8 pad4A0[0x30];
    s128 position;
    u8 pad4E0[0x60];
    Model *model;
    u8 pad544[12];
    u8 field550[0x74];
    u8 disabled;
    u8 pad5C5[0x68C - 0x5C5];
    s32 index;
};
struct VLocalIdleState {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x28];
    s32 field40;
    f32 elapsed, time;
    u8 ready;
};
struct EntityState {
    void *vt;
    u8 pad[0x3C];
    union { u8 flag40; s32 field40; };
    f32 elapsed;
    union { f32 time; s32 field48; };
    union { u8 ready; f32 value; };
};

extern "C" {
void EntityOwnedEffectList_update(s32 *);
void shortShake_getOffset(void *, f32, f32);
void Timer_advance(f32 *, f32);
s32 VLocalIdleState_shouldBreak(VLocalIdleState *);
Request *effects_playAt(Request *, const Name *, s128);
Effect *EffectHandle_placement(Request *);
void *getGameValues();
void *getAreaValues();
void Variables_setNumber(void *, const Name *, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
void *chipKind_fromText(Name *);
void *breakable_replaceEnergyInDemo(void *);
void chipItems_drop(s32, s128, s128, void *, s32, s32, f32);
EntityState *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name *);
void Timer_set(f32 *, f32);
void EntityOwnedEffectList_construct(s32 *);
void EntityState_changeTo(VLocalIdleState *, EntityState *);
f32 Animator_getLength(void *, s32);
void Timer_wrap(f32 *, f32);
f32 Timer_get(f32 *);
void Animator_setFirstTime(void *, f32);
extern char D_00715FE8[], D_00715F70[];
extern u8 VBrokenState_vtable[], VLocalIdleState_vtable[];
}

extern "C" void VLocalIdleState_onUpdate(VLocalIdleState *self)
{
    Name empty;
    Request request;
    Name copy;
    f32 duration = self->owner->duration;
    EntityOwnedEffectList_update(&self->field40);
    if (self->elapsed > 0.0f) {
        shortShake_getOffset(self->owner->field550, self->elapsed, duration);
        Timer_advance(&self->elapsed, 1.0f);
    }
    if (VLocalIdleState_shouldBreak(self))
        Timer_advance(&self->elapsed, 1.0f);
    if (self->owner->active)
        self->ready = 1;
    if (self->owner->index < 0 && self->ready)
        Timer_advance(&self->elapsed, 1.0f);

    if (self->elapsed > 0.0f || (self->owner->trigger.nonempty() && VLocalIdleState_shouldBreak(self))) {
        shortShake_getOffset(self->owner->field550, self->elapsed, duration);
        Owner *owner = self->owner;
        if (owner->index >= 0) {
            if (!owner->disabled) {
                /* matching device: preserve the temporary and clear its halves separately. */
                volatile Name &zero = empty;
                s128 za, zb;
                /* matching device: use different registers for the two zero quadwords. */
                asm("por %1,$0,$0\n\tpor %0,$0,$0" : "=r"(zb), "=r"(za));
                zero.a = za;
                zero.b = zb;
                /* matching device: start the comparison after both stores. */
                while (0) {}
                if (owner->effect.nonempty()) {
                    request.key.a = owner->effect.a;
                    /* matching device: store the low half before forming the request address. */
                    while (0) {}
                    s128 pos;
                    /* matching device: load the point between the two halves of the key. */
                    asm volatile("lq %0,%1" : "=r"(pos) : "m"(owner->point), "r"(&request), "r"(&copy));
                    request.key.b = owner->effect.b;
                    copy = request.key;
                    request.extra.a = 0;
                    request.extra.b = 0;
                    effects_playAt(&request, &copy, pos);
                    EffectHandle_placement(&request)->scale = m2c_ee_vec4_bits(5.0f, 5.0f, 5.0f, 1.0f);
                }
            }
            Callback *cb = &self->owner->callback;
            cb->vt[0](cb, 1);
            if (self->owner->flagB) {
                void *p = getGameValues();
                Variables_setNumber(p, &self->owner->notify, 1);
            }
            if (self->owner->flagA) {
                void *p = getAreaValues();
                Variables_setNumber(p, &self->owner->notify, 1);
            }
            Owner *source = self->owner;
            if (!source->disabled) {
                Name *name = &source->spawn;
                Name *extra = &request.extra;
                s128 z;
                /* matching device: share one zero register between the two stores. */
                asm("por %0,$0,$0" : "=r"(z));
                Name &blank = *extra;
                blank.a = z;
                blank.b = z;
                if (name->nonempty()) {
                    s128 pos = source->position;
                    Vec offset = (Vec)simd_Vector_make(0.0f, 10.0f, 0.0f, 1.0f);
                    Vec point = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
                    s128 rotation = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
#ifdef VERSION_SCPS_15096
                    void *kind = chipKind_fromText(name);
#else
                    void *kind = breakable_replaceEnergyInDemo(chipKind_fromText(name));
#endif
                    chipItems_drop(0, (s128)point, rotation, kind, 1, 0, 0.0f);
                }
                EntityState *next = _Znwj(0x50);
                Octaword_fromText(extra, D_00715FE8);
                EntityState_construct_base(next, extra);
                next->vt = VBrokenState_vtable;
                next->flag40 = 0;
                Timer_set(&next->elapsed, 0.0f);
                EntityOwnedEffectList_construct(&next->field48);
                Timer_set(&next->value, 0.0f);
                EntityState_changeTo(self, next);
                return;
            }
        } else {
            EntityState *next = _Znwj(0x50);
            Octaword_fromText(&request.extra, D_00715F70);
            EntityState_construct_base(next, &request.extra);
            next->vt = VLocalIdleState_vtable;
            EntityOwnedEffectList_construct(&next->field40);
            Timer_set(&next->elapsed, 0.0f);
            Timer_set(&next->time, 0.0f);
            next->ready = 0;
            EntityState_changeTo(self, next);
            return;
        }
    }

    Owner *owner = self->owner;
    /* matching device: keep the owner load in the branch delay slots. */
    while (0) {}
    if (owner->animation.nonempty(request.extra)) {
        Timer_advance(&self->time, 1.0f);
        Timer_wrap(&self->time, Animator_getLength(self->owner->model->handle, 0));
        Owner *current = self->owner;
        f32 time = Timer_get(&self->time);
        Animator_setFirstTime(current->model->handle, time);
        current->time = time;
    }
}
