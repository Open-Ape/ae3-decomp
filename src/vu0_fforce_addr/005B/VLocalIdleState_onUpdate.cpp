/* matching device: -mvu0-use-vf1-vf31 for the spawn position and -fforce-addr for owner loads. */
#include "m2c_ee_packed.h"
#include "mmi.h"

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
void func_00378D5C(s32 *);
void func_0037A450(void *, f32, f32);
void Timer_advance(f32 *, f32);
s32 func_005C1FC4(VLocalIdleState *);
Request *func_00165578(Request *, const Name *, s128);
Effect *func_001652A8(Request *);
void *func_002716BC();
void *func_00271764();
void func_00371424(void *, const Name *, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00207574(Name *);
void *func_00371DE4(void *);
void func_00207650(s32, s128, s128, void *, s32, s32, f32);
EntityState *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name *);
void Timer_set(f32 *, f32);
void func_00378C50(s32 *);
void func_003781D0(VLocalIdleState *, EntityState *);
f32 func_0023CAE8(void *, s32);
void func_0037A6FC(f32 *, f32);
f32 Timer_get(f32 *);
void func_0023C898(void *, f32);
extern char D_00715FE8[], D_00715F70[];
extern u8 VBrokenState_vtable[], VLocalIdleState_vtable[];
}

extern "C" void VLocalIdleState_onUpdate(VLocalIdleState *self)
{
    Name empty;
    Request request;
    Name copy;
    f32 duration = self->owner->duration;
    func_00378D5C(&self->field40);
    if (self->elapsed > 0.0f) {
        func_0037A450(self->owner->field550, self->elapsed, duration);
        Timer_advance(&self->elapsed, 1.0f);
    }
    if (func_005C1FC4(self))
        Timer_advance(&self->elapsed, 1.0f);
    if (self->owner->active)
        self->ready = 1;
    if (self->owner->index < 0 && self->ready)
        Timer_advance(&self->elapsed, 1.0f);

    if (self->elapsed > 0.0f || (self->owner->trigger.nonempty() && func_005C1FC4(self))) {
        func_0037A450(self->owner->field550, self->elapsed, duration);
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
                    func_00165578(&request, &copy, pos);
                    func_001652A8(&request)->scale = m2c_ee_vec4_bits(5.0f, 5.0f, 5.0f, 1.0f);
                }
            }
            Callback *cb = &self->owner->callback;
            cb->vt[0](cb, 1);
            if (self->owner->flagB) {
                void *p = func_002716BC();
                func_00371424(p, &self->owner->notify, 1);
            }
            if (self->owner->flagA) {
                void *p = func_00271764();
                func_00371424(p, &self->owner->notify, 1);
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
                    Vec offset = (Vec)func_0044BD3C(0.0f, 10.0f, 0.0f, 1.0f);
                    Vec point = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
                    s128 rotation = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
#ifdef VERSION_SCPS_15096
                    void *kind = func_00207574(name);
#else
                    void *kind = func_00371DE4(func_00207574(name));
#endif
                    func_00207650(0, (s128)point, rotation, kind, 1, 0, 0.0f);
                }
                EntityState *next = _Znwj(0x50);
                Octaword_fromText(extra, D_00715FE8);
                EntityState_construct_base(next, extra);
                next->vt = VBrokenState_vtable;
                next->flag40 = 0;
                Timer_set(&next->elapsed, 0.0f);
                func_00378C50(&next->field48);
                Timer_set(&next->value, 0.0f);
                func_003781D0(self, next);
                return;
            }
        } else {
            EntityState *next = _Znwj(0x50);
            Octaword_fromText(&request.extra, D_00715F70);
            EntityState_construct_base(next, &request.extra);
            next->vt = VLocalIdleState_vtable;
            func_00378C50(&next->field40);
            Timer_set(&next->elapsed, 0.0f);
            Timer_set(&next->time, 0.0f);
            next->ready = 0;
            func_003781D0(self, next);
            return;
        }
    }

    Owner *owner = self->owner;
    /* matching device: keep the owner load in the branch delay slots. */
    while (0) {}
    if (owner->animation.nonempty(request.extra)) {
        Timer_advance(&self->time, 1.0f);
        func_0037A6FC(&self->time, func_0023CAE8(self->owner->model->handle, 0));
        Owner *current = self->owner;
        f32 time = Timer_get(&self->time);
        func_0023C898(current->model->handle, time);
        current->time = time;
    }
}
