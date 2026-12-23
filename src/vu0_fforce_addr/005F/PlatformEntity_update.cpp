/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for matrix operations and field addresses. */
#include "game/entity/PlatformEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU constant to construct the identity rows. */
register Vec unit asm("vf0");

static inline s32 IsZero(s128 v)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    u64 mask = ~(u64)packed;
    s32 flag;
    /* matching device: keep the zero test separate from the name predicate. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(mask));
    return flag;
}

static inline s64 AnimZero(s128 v)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    u64 mask = ~(u64)packed;
    s64 flag = mask == 0;
    /* matching device: issue this test during the position transform. */
    asm("" : "+r"(flag));
    return flag;
}

struct Name {
    s128 a, b;
    bool empty(s32 low) const { return low && IsZero(b); }
    bool empty() const { return IsZero(a) && IsZero(b); }
    int nonempty() const
    {
        bool empty = AnimZero(a) && IsZero(b);
        return !empty;
    }
};
struct Matrix {
    s128 x, y, z, w;
    void identity()
    {
        w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        y = m2c_ee_pcpyud(w, 0);
        x = m2c_ee_prot3w(y);
        z = m2c_ee_prot3w(x);
    }
    Vec transform(Vec point) const
    {
        Vec v = __builtin_mips5900_vmulbc(15, (Vec)x, point, 1, point);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)y, point, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)z, point, 4, v);
        return __builtin_mips5900_vmaddbc(15, v, (Vec)w, point, 8, v);
    }
};

struct Model { u8 pad[0xFC]; void *handle; };
struct Value {
    u8 pad0[0x10];
    f32 fraction;
    u8 pad14[0x80 - 0x14];
    s128 vector;
};
struct Callback { void (**vt)(Callback *, s32); };
struct Listener {
    struct Methods {
        void *pad;
        Value *(*apply)(Listener *, void *);
    } *vt;
};
struct Controller {
    struct Methods {
        void (*update)(Controller *);
        void (*matrix)(Matrix *, Controller *);
    } *vt;
};

extern "C" {
void Timer_advance(f32 *, f32);
void func_00377EE8(void *);
void func_0037B540(PlatformEntity *, void *);
void func_0037F978(Matrix *, void *, const Matrix *);
Matrix *func_0037FF04(void *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_0023CDB4(void *);
s32 func_0023C168(void *, const Name *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Entity *entities_find_0020B150(const Name *);
f32 func_0023CAE8(void *, s32);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void func_0023C898(void *, f32);
void func_005F645C(PlatformEntity *);
void func_005F64C0(PlatformEntity *);
void func_005F6524(PlatformEntity *);
void *func_0023CAA4(void *, s32);
f32 func_0023CAC8(void *, s32);
void func_0025E844(void *, f32, f32, Model *, s32, s32, void *);
s32 MessagePipe_takeText(Value *, const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00315A0C(const Name *, s128, s128, s32, s32, s32, s32);
void func_00377EE0(Value *);
void func_0038302C(void *);
extern f32 D_00635488;
extern const f32 D_0071ACD4;
extern const s128 D_0071A7D0, D_0071A7E0, D_0071A800, D_0071ACB0;
extern const char D_0071ACC0[];
}

static inline Value *Lookup(Name *source, s32 low)
{
    if (source->empty(low))
        return 0;
    Entity *node = entities_find_0020B150(source);
    if (node)
        return (Value *)node->query(D_0071ACB0);
    return 0;
}

static inline f32 First(s128 v)
{
    /* matching device: transfer the low word through t7. */
    register f32 f asm("t7");
    /* matching device: take the low word of the selected vector. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" void PlatformEntity_update(PlatformEntity *self)
{
    Matrix product, bone, change, inverse, temp;
    /* matching device: keep both stores of the empty name. */
    volatile Name zero;
    f32 scaled, sampled, wrapped;

    Matrix *joint = &bone;
    ++self->updates;
    Timer_advance(&self->time, 1.0f);
    Timer_advance(&self->touchTime, 1.0f);
    func_00377EE8(self->transmitter);
    func_0037B540(self, self->messages);
    func_0037F978(&product, self->mover, (Matrix *)self->local);
    Matrix *base = func_0037FF04(self->mover);
    Controller *ctrl = (Controller *)self->plugin;
    ctrl->vt->matrix(joint, ctrl);
    func_00441F40(&product);
    func_00441F70(&product, base, joint);
    *(Matrix *)self->local = product;
    *(Matrix *)self->base = *func_0037FF04(self->mover);

    func_00441F40(&product);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    /* matching device: keep the identity Z row in t6 for both copies. */
    register s128 z asm("t6") = m2c_ee_prot3w(x);
    s128 bits = m2c_ee_ppach(0, m2c_ee_pceqw(((Name *)&self->settings.bone)->a, 0));
    /* matching device: invert the packed name mask in t7 before storing the Z row. */
    register u64 mask asm("t7") = ~(u64)bits;
    s32 low;
    /* matching device: keep the reduction separate from the high half test. */
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(mask));
    product.w = w;
    product.y = y;
    /* matching device: store X after the comparison while Z is still live. */
    asm("sq %1,%0" : "=m"(product.x) : "r"(x), "r"(z), "r"(low));
    bone.z = z;
    /* matching device: leave the final Z store for the branch delay slot. */
    asm("" : "+r"(z) : "r"(low));
    bone.w = w;
    bone.y = y;
    bone.x = x;
    product.z = z;
    if (!((Name *)&self->settings.bone)->empty(low)) {
        void *handle = ((Model *)self->model)->handle;
        if (handle) {
            Matrix *matrices = func_0023CDB4(handle);
            s32 index = func_0023C168(handle, (Name *)&self->settings.bone);
            if (index >= 0)
                bone = matrices[index];
        }
    }

    Matrix *previous = (Matrix *)self->world;
    func_00441F40(&product);
    func_00441F70(&product, (Matrix *)self->local, joint);
    func_00441F40(&temp);
    inverse = *func_00359F44(&temp, previous);
    func_00441F40(&change);
    func_00441F70(&change, &product, &inverse);
    *(Matrix *)self->change = change;
    *(Matrix *)self->world = product;
    if (self->updates == 1) {
        func_00441F40(&inverse);
        inverse.identity();
        temp = inverse;
        *(Matrix *)self->change = temp;
    }
    s128 old = (s128)self->position;
    Matrix *world = func_0037FF04(self->mover);
    Vec position = world->transform((Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f));
    self->position = position;
    s128 delta = (s128)__builtin_mips5900_vsub(15, position, (Vec)old, position);
    self->movement = (simd::Vector)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, delta)), delta);

    zero.a = 0;
    zero.b = 0;
    if (((Name *)&self->settings.animation)->nonempty()) {
        void *handle = ((Model *)self->model)->handle;
        if (!((Name *)&self->settings.trigger)->empty()) {
            Entity *node = entities_find_0020B150((Name *)&self->settings.trigger);
            if (node) {
                f32 fraction = ((Value *)node->query(D_0071A800))->fraction;
                Timer_set(&scaled, fraction * func_0023CAE8(handle, 0));
                self->animationTime = scaled;
            }
        } else {
            /* matching device: compute the shared low-half test in t7. */
            register s32 flag asm("t7") = IsZero(((Name *)&self->settings.animationSource)->a);
            /* matching device: preserve the predicate across both name checks. */
            asm("" : "+r"(flag));
            if (!((Name *)&self->settings.animationSource)->empty(flag)) {
                /* A configured source must resolve to a value. */
                Value *value = Lookup((Name *)&self->settings.animationSource, flag);
                Timer_set(&sampled, First(value->vector));
                self->animationTime = sampled;
            } else {
                Timer_advance(&self->animationTime, 1.0f);
                if (Timer_get(&self->animationTime) > func_0023CAE8(handle, 0)) {
                    f32 time = Timer_get(&self->animationTime);
                    Timer_set(&wrapped, time - func_0023CAE8(handle, 0));
                    self->animationTime = wrapped;
                }
            }
        }
        func_0023C898(handle, Timer_get(&self->animationTime));
    }
    if (self->settings.listener)
        ((Listener *)self->settings.listener)->vt->apply((Listener *)self->settings.listener, &self->place);
    ((Controller *)self->plugin)->vt->update((Controller *)self->plugin);
    if (!self->snap) {
        f32 elapsed = Timer_get(&self->touchTime);
        /* matching device: form the 0.1f threshold address in t2. */
        register const f32 *threshold asm("t2") = &D_0071ACD4;
        /* matching device: load the threshold through the computed address. */
        asm("" : "+r"(threshold));
        if (elapsed > *threshold)
            ((Callback *)&self->trigger)->vt[0]((Callback *)&self->trigger, 0);
    }
    func_005F645C(self);
    func_005F64C0(self);
    func_005F6524(self);
    if (!((Name *)&self->settings.animation)->empty() && self->model) {
        void *handle = ((Model *)self->model)->handle;
        if (handle && self->visible) {
            f32 delta = D_00635488;
            void *track = func_0023CAA4(handle, 0);
            f32 time = func_0023CAC8(handle, 0);
            func_0025E844(track, time - delta, delta, (Model *)self->model, 3, 0, (s128 *)self->motionEvents);
        }
    }
    if (MessagePipe_takeText((Value *)self->query(D_0071A7D0), D_0071ACC0) && self->ride.pending) {
        s128 forward = func_0044BD3C(0.0f, 0.0f, 1.0f, 1.0f);
        func_00315A0C((Name *)&self->ride.monkey, (s128)self->ride.owner->position, forward, 0, 0, 0, 0);
        PlatformEntity *owner = self->ride.owner;
        s128 key = D_0071A7E0;
        /* matching device: fetch both arguments before clearing the pending flag. */
        while (0) {}
        self->ride.pending = 0;
        func_00377EE0((Value *)owner->query(key));
    }
    if (self->snap)
        func_0038302C(self->snap);
}
