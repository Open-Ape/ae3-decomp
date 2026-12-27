/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for matrix operations and field addresses. */
#include "game/entity/PlatformEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU constant to construct the identity rows. */
register Vec unit asm("vf0");

static inline s64 AnimZero(s128 v)
{
    u64 flag = nameDifference(v, 0) == 0;
    /* matching device: issue this test during the position transform. */
    asm("" : "+r"(flag));
    return flag;
}

struct Name {
    s128 a, b;
    bool empty(s32 low) const { return low && emptyName(b); }
    bool empty() const { return emptyName(a) && emptyName(b); }
    int nonempty() const
    {
        bool empty = AnimZero(a) && emptyName(b);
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
void InfTransmitter_update(void *);
void playEffectFromMessage(PlatformEntity *, void *);
void PathMotion_update(Matrix *, void *, const Matrix *);
Matrix *PathMotion_getMatrix(void *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Animator_getLocalMtxArray(void *);
s32 Animator_findNode(void *, const Name *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
Entity *entities_findByName(const Name *);
f32 Animator_getLength(void *, s32);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Animator_setFirstTime(void *, f32);
void PlatformEntity_takeDisplayMessages(PlatformEntity *);
void PlatformEntity_takeCollisionMessages(PlatformEntity *);
void PlatformEntity_takeSensorMessages(PlatformEntity *);
void *Animator_getMotionId(void *, s32);
f32 Animator_getTime(void *, s32);
void motionEvents_play(void *, f32, f32, Model *, s32, s32, void *);
s32 MessagePipe_takeText(Value *, const char *);
s128 simd_Vector_make(f32, f32, f32, f32);
void *MonkeyEntity_create(const Name *, s128, s128, s32, s32, s32, s32);
void InfTransmitter_turnOff(Value *);
void SnapPlayer_update(void *);
extern f32 game_pictureTime;
extern const f32 D_0071ACD4;
extern const s128 D_0071A7D0, D_0071A7E0, D_0071A800, D_0071ACB0;
extern const char D_0071ACC0[];
}

static inline Value *Lookup(Name *source, s32 low)
{
    if (source->empty(low))
        return 0;
    Entity *node = entities_findByName(source);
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
    InfTransmitter_update(self->transmitter);
    playEffectFromMessage(self, self->messages);
    PathMotion_update(&product, self->mover, (Matrix *)self->local);
    Matrix *base = PathMotion_getMatrix(self->mover);
    Controller *ctrl = (Controller *)self->plugin;
    ctrl->vt->matrix(joint, ctrl);
    Matrix_construct(&product);
    Matrix_multiply(&product, base, joint);
    *(Matrix *)self->local = product;
    *(Matrix *)self->base = *PathMotion_getMatrix(self->mover);

    Matrix_construct(&product);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    /* matching device: keep the identity Z row in t6 for both copies. */
    register s128 z asm("t6") = m2c_ee_prot3w(x);
    u64 bits = equalWords(((Name *)&self->settings.bone)->a, 0);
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
            Matrix *matrices = Animator_getLocalMtxArray(handle);
            s32 index = Animator_findNode(handle, (Name *)&self->settings.bone);
            if (index >= 0)
                bone = matrices[index];
        }
    }

    Matrix *previous = (Matrix *)self->world;
    Matrix_construct(&product);
    Matrix_multiply(&product, (Matrix *)self->local, joint);
    Matrix_construct(&temp);
    inverse = *Matrix_invert(&temp, previous);
    Matrix_construct(&change);
    Matrix_multiply(&change, &product, &inverse);
    *(Matrix *)self->change = change;
    *(Matrix *)self->world = product;
    if (self->updates == 1) {
        Matrix_construct(&inverse);
        inverse.identity();
        temp = inverse;
        *(Matrix *)self->change = temp;
    }
    s128 old = self->position;
    Matrix *world = PathMotion_getMatrix(self->mover);
    Vec position = world->transform((Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f));
    self->position = position;
    s128 delta = (s128)__builtin_mips5900_vsub(15, position, (Vec)old, position);
    self->movement = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, delta)), delta);

    zero.a = 0;
    zero.b = 0;
    if (((Name *)&self->settings.animation)->nonempty()) {
        void *handle = ((Model *)self->model)->handle;
        if (!((Name *)&self->settings.trigger)->empty()) {
            Entity *node = entities_findByName((Name *)&self->settings.trigger);
            if (node) {
                f32 fraction = ((Value *)node->query(D_0071A800))->fraction;
                Timer_set(&scaled, fraction * Animator_getLength(handle, 0));
                self->animationTime = scaled;
            }
        } else {
            /* matching device: compute the shared low-half test in t7. */
            register s32 flag asm("t7") = emptyName(((Name *)&self->settings.animationSource)->a);
            /* matching device: preserve the predicate across both name checks. */
            asm("" : "+r"(flag));
            if (!((Name *)&self->settings.animationSource)->empty(flag)) {
                /* A configured source must resolve to a value. */
                Value *value = Lookup((Name *)&self->settings.animationSource, flag);
                Timer_set(&sampled, First(value->vector));
                self->animationTime = sampled;
            } else {
                Timer_advance(&self->animationTime, 1.0f);
                if (Timer_get(&self->animationTime) > Animator_getLength(handle, 0)) {
                    f32 time = Timer_get(&self->animationTime);
                    Timer_set(&wrapped, time - Animator_getLength(handle, 0));
                    self->animationTime = wrapped;
                }
            }
        }
        Animator_setFirstTime(handle, Timer_get(&self->animationTime));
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
    PlatformEntity_takeDisplayMessages(self);
    PlatformEntity_takeCollisionMessages(self);
    PlatformEntity_takeSensorMessages(self);
    if (!((Name *)&self->settings.animation)->empty() && self->model) {
        void *handle = ((Model *)self->model)->handle;
        if (handle && self->visible) {
            f32 delta = game_pictureTime;
            void *track = Animator_getMotionId(handle, 0);
            f32 time = Animator_getTime(handle, 0);
            motionEvents_play(track, time - delta, delta, (Model *)self->model, 3, 0, (s128 *)self->motionEvents);
        }
    }
    if (MessagePipe_takeText((Value *)self->query(D_0071A7D0), D_0071ACC0) && self->ride.pending) {
        s128 forward = simd_Vector_make(0.0f, 0.0f, 1.0f, 1.0f);
        MonkeyEntity_create((Name *)&self->ride.monkey, self->ride.owner->position, forward, 0, 0, 0, 0);
        PlatformEntity *owner = self->ride.owner;
        s128 key = D_0071A7E0;
        /* matching device: fetch both arguments before clearing the pending flag. */
        while (0) {}
        self->ride.pending = 0;
        InfTransmitter_turnOff((Value *)owner->query(key));
    }
    if (self->snap)
        SnapPlayer_update(self->snap);
}
